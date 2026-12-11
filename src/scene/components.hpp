#pragma once

#include "render/batch/draw_call.hpp"
#include "render/sprite/tileset.hpp"

#include <bgfx/bgfx.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace scene {
	struct Transform {
		float x = 0.0f;
		float y = 0.0f;
	};

	struct Sprite {
		bgfx::TextureHandle texture = BGFX_INVALID_HANDLE;
		render::Rectf uv{ 0.0f, 0.0f, 1.0f, 1.0f };
		float width = 0.0f;
		float height = 0.0f;
		float anchorX = 0.0f;
		float anchorY = 0.0f;
		float scale = 1.0f;
		size_t layer = 0;
		render::Color tint;
		bool flipX = false;
		bool visible = true;
	};

	struct Tilemap {
		static constexpr uint16_t kEmptyTile = UINT16_MAX;
		const render::Tileset* tileset = nullptr;
		uint32_t width = 0;
		uint32_t height = 0;
		float tileSize = 16.0f;
		float anchorX = 0.0f;
		float anchorY = 0.0f;
		size_t layer = 0;
		std::vector<uint16_t> tiles;
	};
}