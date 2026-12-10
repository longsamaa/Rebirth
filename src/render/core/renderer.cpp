#include "render/core/renderer.hpp"

#include "platform/window.hpp"

#include <bgfx/bgfx.h>
#include <bgfx/platform.h>
#include <spdlog/spdlog.h>

#include <stdexcept>

namespace render {
	namespace {
		constexpr uint32_t kClearColor = 0x1e1e2eff;
	}

	Renderer::Renderer(const platform::Window& window)
		: m_Width(static_cast<uint32_t>(window.PixelWidth()))
		, m_Height(static_cast<uint32_t>(window.PixelHeight()))
		, m_ResetFlags(BGFX_RESET_VSYNC)
	{
		bgfx::renderFrame();

		bgfx::Init init;
		init.platformData.nwh = window.NativeHandle();
		init.platformData.ndt = window.NativeDisplay();
		if (window.NativeType() == platform::NativeWindowType::Wayland) {
			init.platformData.type = bgfx::NativeWindowHandleType::Wayland;
		}
		if (init.platformData.nwh == nullptr) {
			throw std::runtime_error("Cannot get native window handle");
		}

		init.resolution.width = m_Width;
		init.resolution.height = m_Height;
		init.resolution.reset = m_ResetFlags;

		if (!bgfx::init(init)) {
			throw std::runtime_error("bgfx::init failed");
		}

		spdlog::info("Renderer: {}", bgfx::getRendererName(bgfx::getRendererType()));

		bgfx::setViewClear(kClearView, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, kClearColor, 1.0f, 0);
		bgfx::setViewRect(kClearView, 0, 0, bgfx::BackbufferRatio::Equal);
	}

	Renderer::~Renderer()
	{
		bgfx::shutdown();
	}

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
}