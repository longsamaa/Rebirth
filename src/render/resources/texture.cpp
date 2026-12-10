#include "render/resources/texture.hpp"

#include "core/file.hpp"

#include <bimg/bimg.h>
#include <bimg/decode.h>
#include <bx/allocator.h>
#include <spdlog/spdlog.h>

#include <stdexcept>
#include <utility>

namespace render {
	namespace {
		bx::AllocatorI* imageAllocator()
		{
			static bx::DefaultAllocator allocator;
			return &allocator;
		}
	}

	Texture::Texture(bgfx::TextureHandle handle, uint32_t width, uint32_t height)
		: m_Handle(handle)
		, m_Width(width)
		, m_Height(height)
	{}

	Texture::~Texture()
	{
		Destroy();
	}

	Texture::Texture(Texture&& other) noexcept
		: m_Handle(std::exchange(other.m_Handle, bgfx::TextureHandle{ bgfx::kInvalidHandle }))
		, m_Width(std::exchange(other.m_Width, 0u))
		, m_Height(std::exchange(other.m_Height, 0u))
	{}

	Texture& Texture::operator=(Texture&& other) noexcept
	{
		if (this != &other) {
			Destroy();
			m_Handle = std::exchange(other.m_Handle, bgfx::TextureHandle{ bgfx::kInvalidHandle });
			m_Width = std::exchange(other.m_Width, 0u);
			m_Height = std::exchange(other.m_Height, 0u);
		}
		return *this;
	}

	void Texture::Destroy()
	{
		if (bgfx::isValid(m_Handle)) {
			bgfx::destroy(m_Handle);
			m_Handle = BGFX_INVALID_HANDLE;
		}
	}

	Texture Texture::LoadFromFile(const std::string& path, uint64_t flags)
	{
		const std::vector<uint8_t> bytes = core::ReadFileBytes(path);

		bimg::ImageContainer* image = bimg::imageParse(
			imageAllocator(), bytes.data(), static_cast<uint32_t>(bytes.size()), bimg::TextureFormat::RGBA8);
		if (image == nullptr) {
			throw std::runtime_error("Cannot decode image: " + path);
		}

		const bgfx::Memory* mem = bgfx::copy(image->m_data, image->m_size);
		const uint32_t width = image->m_width;
		const uint32_t height = image->m_height;
		bimg::imageFree(image);

		bgfx::TextureHandle handle = bgfx::createTexture2D(
			static_cast<uint16_t>(width), static_cast<uint16_t>(height),
			false, 1, bgfx::TextureFormat::RGBA8, flags, mem);
		if (!bgfx::isValid(handle)) {
			throw std::runtime_error("Cannot create texture: " + path);
		}
		bgfx::setName(handle, path.c_str());

		spdlog::info("Texture loaded: {} ({}x{})", path, width, height);
		return Texture(handle, width, height);
	}

	Texture Texture::CreateRgba8(uint32_t width, uint32_t height, const void* pixels, const std::string& name, uint64_t flags)
	{
		const bgfx::Memory* mem = bgfx::copy(pixels, width * height * 4);
		bgfx::TextureHandle handle = bgfx::createTexture2D(
			static_cast<uint16_t>(width), static_cast<uint16_t>(height),
			false, 1, bgfx::TextureFormat::RGBA8, flags, mem);
		if (!bgfx::isValid(handle)) {
			throw std::runtime_error("Cannot create texture: " + name);
		}
		bgfx::setName(handle, name.c_str());
		return Texture(handle, width, height);
	}

	bgfx::TextureHandle Texture::Handle() const
	{
		return m_Handle;
	}

	uint32_t Texture::Width() const
	{
		return m_Width;
	}

	uint32_t Texture::Height() const
	{
		return m_Height;
	}

	bool Texture::IsValid() const
	{
		return bgfx::isValid(m_Handle);
	}
}