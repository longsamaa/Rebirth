#pragma once

struct SDL_Window;

namespace platform {

	enum class NativeWindowType {
		Default,
		Wayland
	};

	class Window {
	public:
		Window(const char* title, int width, int height);
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;
		Window(Window&&) = delete;
		Window& operator=(Window&&) = delete;

		SDL_Window* Handle() const { return m_Window; }
		void* NativeHandle() const;
		void* NativeDisplay() const;
		NativeWindowType NativeType() const;

		int PixelWidth() const;
		int PixelHeight() const;

	private:
		SDL_Window* m_Window = nullptr;
	};

}
