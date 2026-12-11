#pragma once

#include <cstdint>

namespace platform {
	class Window;
}

namespace render {
	class BgfxContext {
	public:
		BgfxContext(const platform::Window& window, uint32_t width, uint32_t height, uint32_t resetFlags);
		~BgfxContext();

		BgfxContext(const BgfxContext&) = delete;
		BgfxContext& operator=(const BgfxContext&) = delete;
		BgfxContext(BgfxContext&&) = delete;
		BgfxContext& operator=(BgfxContext&&) = delete;
	};
}
