#pragma once

#include "render/draw_call.hpp"

#include <bgfx/bgfx.h>

#include <vector>

namespace render {

	class RenderLayer {
	public:
		explicit RenderLayer(bgfx::ViewId view);

		RenderLayer(const RenderLayer&) = delete;
		RenderLayer& operator=(const RenderLayer&) = delete;

		void Begin();
		void Draw(const DrawCall& call);
		void End(bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler);

		bgfx::ViewId View() const { return m_View; }
		size_t CallCount() const { return m_Calls.size(); }
		uint32_t SubmitCount() const { return m_SubmitCount; }

	private:
		struct Vertex {
			float x;
			float y;
			float z;
			float u;
			float v;
			uint32_t abgr;
		};

		void SubmitBatch(size_t first, size_t count, bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler);

		static bgfx::VertexLayout& Layout();

		bgfx::ViewId m_View;
		std::vector<DrawCall> m_Calls;
		uint32_t m_SubmitCount = 0;
		bool m_Begun = false;
	};

}
