#include "platform/window.hpp"

#include <SDL3/SDL.h>

#include <cstdint>
#include <stdexcept>
#include <string>

namespace platform {
#if defined(SDL_PLATFORM_LINUX)
	namespace {
		bool isWayland()
		{
			const char* driver = SDL_GetCurrentVideoDriver();
			return driver != nullptr && SDL_strcmp(driver, "wayland") == 0;
		}
	}
#endif

	Window::Window(const char* title, int width, int height)
		: m_Window(SDL_CreateWindow(title, width, height, SDL_WINDOW_HIGH_PIXEL_DENSITY))
	{
		if (m_Window == nullptr) {
			throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
		}
	}

	Window::~Window()
	{
		SDL_DestroyWindow(m_Window);
	}

	void* Window::NativeHandle() const
	{
		SDL_PropertiesID props = SDL_GetWindowProperties(m_Window);
#if defined(SDL_PLATFORM_WIN32)
		return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#elif defined(SDL_PLATFORM_MACOS)
		return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr);
#elif defined(SDL_PLATFORM_LINUX)
		if (isWayland()) {
			return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);
		}
		return reinterpret_cast<void*>(static_cast<uintptr_t>(
			SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0)));
#else
		return nullptr;
#endif
	}

	void* Window::NativeDisplay() const
	{
#if defined(SDL_PLATFORM_LINUX)
		SDL_PropertiesID props = SDL_GetWindowProperties(m_Window);
		if (isWayland()) {
			return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
		}
		return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr);
#else
		return nullptr;
#endif
	}

	NativeWindowType Window::NativeType() const
	{
#if defined(SDL_PLATFORM_LINUX)
		if (isWayland()) {
			return NativeWindowType::Wayland;
		}
#endif
		return NativeWindowType::Default;
	}

	int Window::PixelWidth() const
	{
		int w = 0;
		SDL_GetWindowSizeInPixels(m_Window, &w, nullptr);
		return w;
	}

	int Window::PixelHeight() const
	{
		int h = 0;
		SDL_GetWindowSizeInPixels(m_Window, nullptr, &h);
		return h;
	}

	SDL_Window* Window::Handle() const
	{
		return m_Window;
	}
}