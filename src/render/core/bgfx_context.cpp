#include "render/core/bgfx_context.hpp"

#include "platform/window.hpp"

#include <bgfx/bgfx.h>
#include <bgfx/platform.h>
#include <spdlog/spdlog.h>

#include <stdexcept>

namespace render {
	BgfxContext::BgfxContext(const platform::Window& window, uint32_t width, uint32_t height, uint32_t resetFlags)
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

		init.resolution.width = width;
		init.resolution.height = height;
		init.resolution.reset = resetFlags;

		if (!bgfx::init(init)) {
			throw std::runtime_error("bgfx::init failed");
		}

		spdlog::info("Renderer: {}", bgfx::getRendererName(bgfx::getRendererType()));
	}

	BgfxContext::~BgfxContext()
	{
		bgfx::shutdown();
	}
}
