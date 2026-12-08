#pragma once

#include <bgfx/bgfx.h>

#include <cstdint>
#include <string>

namespace render {

	class Texture {
	public:
		Texture() = default;
		~Texture();

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;
		Texture(Texture&& other) noexcept;
		Texture& operator=(Texture&& other) noexcept;

		static Texture LoadFromFile(const std::string& path, uint64_t flags = BGFX_SAMPLER_POINT | BGFX_SAMPLER_UVW_CLAMP);
		static Texture CreateRgba8(uint32_t width, uint32_t height, const void* pixels, const std::string& name,
			uint64_t flags = BGFX_SAMPLER_POINT | BGFX_SAMPLER_UVW_CLAMP);

		bgfx::TextureHandle Handle() const { return m_Handle; }
		uint32_t Width() const { return m_Width; }
		uint32_t Height() const { return m_Height; }
		bool IsValid() const { return bgfx::isValid(m_Handle); }

	private:
		Texture(bgfx::TextureHandle handle, uint32_t width, uint32_t height);
		void Destroy();

		bgfx::TextureHandle m_Handle = BGFX_INVALID_HANDLE;
		uint32_t m_Width = 0;
		uint32_t m_Height = 0;
	};

}
