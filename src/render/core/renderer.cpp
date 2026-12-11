#include "render/core/renderer.hpp"

#include "platform/window.hpp"

namespace render {
	namespace {
		constexpr uint32_t kClearColor = 0x1e1e2eff;
	}

	Renderer::Renderer(const platform::Window& window)
		: m_Width(static_cast<uint32_t>(window.PixelWidth()))
		, m_Height(static_cast<uint32_t>(window.PixelHeight()))
		, m_ResetFlags(BGFX_RESET_VSYNC)
		, m_Context(window, m_Width, m_Height, m_ResetFlags)
		, m_SpriteProgram(ShaderProgram::Load("vs_sprite", "fs_sprite"))
		, m_TextureSampler("s_texColor", bgfx::UniformType::Sampler)
	{
		bgfx::setViewClear(kClearView, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, kClearColor, 1.0f, 0);
		bgfx::setViewRect(kClearView, 0, 0, bgfx::BackbufferRatio::Equal);
	}

	Renderer::~Renderer() = default;

	void Renderer::Resize(uint32_t width, uint32_t height)
	{
		if (width == m_Width && height == m_Height) {
			return;
		}
		m_Width = width;
		m_Height = height;
		bgfx::reset(m_Width, m_Height, m_ResetFlags);
		bgfx::setViewRect(kClearView, 0, 0, bgfx::BackbufferRatio::Equal);
	}

	void Renderer::BeginFrame()
	{
		bgfx::touch(kClearView);
	}

	void Renderer::EndFrame()
	{
		bgfx::frame();
	}

	uint32_t Renderer::Width() const
	{
		return m_Width;
	}

	uint32_t Renderer::Height() const
	{
		return m_Height;
	}

	bgfx::ProgramHandle Renderer::SpriteProgram() const
	{
		return m_SpriteProgram.Handle();
	}

	bgfx::UniformHandle Renderer::TextureSampler() const
	{
		return m_TextureSampler.Handle();
	}
}
