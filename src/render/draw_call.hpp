#pragma once

#include <bgfx/bgfx.h>

#include <cstdint>

namespace render {

	struct Rectf {
		float x = 0.0f;
		float y = 0.0f;
		float w = 0.0f;
		float h = 0.0f;
	};

	struct Color {
		uint8_t r = 255;
		uint8_t g = 255;
		uint8_t b = 255;
		uint8_t a = 255;

		uint32_t ToAbgr() const
		{
			return (static_cast<uint32_t>(a) << 24) | (static_cast<uint32_t>(b) << 16)
				| (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(r);
		}
	};

	struct DrawCall {
		bgfx::TextureHandle texture = BGFX_INVALID_HANDLE;
		Rectf dst;
		Rectf uv{ 0.0f, 0.0f, 1.0f, 1.0f };
		Color color;
	};

}
