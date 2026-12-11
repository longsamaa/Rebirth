#pragma once

#include "render/batch/draw_call.hpp"

#include <bgfx/bgfx.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace render {
	class Tileset {
	public:
		Tileset() = default;
		Tileset(bgfx::TextureHandle texture, std::vector<Rectf> uvs);

		static Tileset FromGrid(bgfx::TextureHandle texture, const uint32_t& columns, const uint32_t& rows);

		bgfx::TextureHandle Texture() const;
		size_t TileCount() const;
		bool Contains(uint16_t id) const;
		const Rectf& Uv(uint16_t id) const;

		uint16_t AddTile(const Rectf& uv);

	private:
		bgfx::TextureHandle m_Texture = BGFX_INVALID_HANDLE;
		std::vector<Rectf> m_Uvs;
	};
}