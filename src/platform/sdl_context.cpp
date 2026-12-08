#include "platform/sdl_context.hpp"

#include <SDL3/SDL.h>

#include <stdexcept>
#include <string>

namespace platform {

	SdlContext::SdlContext(uint32_t flags)
	{
		if (!SDL_Init(flags)) {
			throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
		}
	}

	SdlContext::~SdlContext()
	{
		SDL_Quit();
	}

}
