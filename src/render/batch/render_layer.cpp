#include "render/batch/render_layer.hpp"

#include <spdlog/spdlog.h>

#include <cassert>

namespace render {
	namespace {
		constexpr uint32_t kVerticesPerQuad = 4;
		constexpr uint32_t kIndicesPerQuad = 6;
		constexpr size_t kMaxQuadsPerBatch = 65536 / kVerticesPerQuad;
		constexpr uint64_t kState = BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A | BGFX_STATE_BLEND_ALPHA;
	}

	RenderLayer::RenderLayer(bgfx::ViewId view)
		: m_View(view)
	{
		bgfx::setViewMode(m_View, bgfx::ViewMode::Sequential);
	}

	bgfx::VertexLayout& RenderLayer::Layout()
	{
		static bgfx::VertexLayout layout = [] {
			bgfx::VertexLayout l;
			l.begin()
				.add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
				.add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
				.add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
				.end();
			return l;
			}();
		return layout;
	}

	void RenderLayer::Begin()
	{
		assert(!m_Begun && "RenderLayer::Begin called twice");
		m_Calls.clear();
		m_SubmitCount = 0;
		m_Begun = true;
	}

	void RenderLayer::Draw(const DrawCall& call)
	{
		assert(m_Begun && "RenderLayer::Draw outside Begin/End");
		if (!bgfx::isValid(call.texture)) {
			return;
		}
		m_Calls.push_back(call);
	}

	void RenderLayer::End(bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler)
	{
		assert(m_Begun && "RenderLayer::End without Begin");
		m_Begun = false;

		size_t first = 0;
		while (first < m_Calls.size()) {
			size_t last = first + 1;
			while (last < m_Calls.size()
				&& last - first < kMaxQuadsPerBatch
				&& m_Calls[last].texture.idx == m_Calls[first].texture.idx) {
				++last;
			}
			SubmitBatch(first, last - first, program, textureSampler);
			first = last;
		}
	}

	void RenderLayer::SubmitBatch(size_t first, size_t count, bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler)
	{
		const uint32_t numVertices = static_cast<uint32_t>(count) * kVerticesPerQuad;
		const uint32_t numIndices = static_cast<uint32_t>(count) * kIndicesPerQuad;

		bgfx::TransientVertexBuffer tvb;
		bgfx::TransientIndexBuffer tib;
		if (!bgfx::allocTransientBuffers(&tvb, Layout(), numVertices, &tib, numIndices)) {
			spdlog::warn("RenderLayer: out of transient buffer space, dropped {} quads", count);
			return;
		}

		auto* vertices = reinterpret_cast<Vertex*>(tvb.data);
		auto* indices = reinterpret_cast<uint16_t*>(tib.data);

		for (size_t i = 0; i < count; ++i) {
			const DrawCall& c = m_Calls[first + i];
			const float x0 = c.dst.x;
			const float y0 = c.dst.y;
			const float x1 = c.dst.x + c.dst.w;
			const float y1 = c.dst.y + c.dst.h;
			const float u0 = c.uv.x;
			const float v0 = c.uv.y;
			const float u1 = c.uv.x + c.uv.w;
			const float v1 = c.uv.y + c.uv.h;
			const uint32_t abgr = c.color.ToAbgr();

			Vertex* v = vertices + i * kVerticesPerQuad;
			v[0] = { x0, y0, 0.0f, u0, v0, abgr };
			v[1] = { x1, y0, 0.0f, u1, v0, abgr };
			v[2] = { x1, y1, 0.0f, u1, v1, abgr };
			v[3] = { x0, y1, 0.0f, u0, v1, abgr };

			const uint16_t base = static_cast<uint16_t>(i * kVerticesPerQuad);
			uint16_t* idx = indices + i * kIndicesPerQuad;
			idx[0] = base;
			idx[1] = static_cast<uint16_t>(base + 1);
			idx[2] = static_cast<uint16_t>(base + 2);
			idx[3] = base;
			idx[4] = static_cast<uint16_t>(base + 2);
			idx[5] = static_cast<uint16_t>(base + 3);
		}

		bgfx::setVertexBuffer(0, &tvb);
		bgfx::setIndexBuffer(&tib);
		bgfx::setTexture(0, textureSampler, m_Calls[first].texture);
		bgfx::setState(kState);
		bgfx::submit(m_View, program);
		++m_SubmitCount;
	}

	bgfx::ViewId RenderLayer::View() const
	{
		return m_View;
	}

	size_t RenderLayer::CallCount() const
	{
		return m_Calls.size();
	}

	uint32_t RenderLayer::SubmitCount() const
	{
		return m_SubmitCount;
	}
}