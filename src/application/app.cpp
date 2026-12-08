#include "application/app.hpp"

#include <SDL3/SDL.h>

#include <cassert>
#include <stdexcept>

namespace application {

	namespace {
		constexpr const char* kWindowTitle = "Rebirth";
		constexpr int kWindowWidth = 1280;
		constexpr int kWindowHeight = 720;
	}

	App* App::s_instance = nullptr;

	App::InstanceGuard::InstanceGuard(App* app)
	{
		if (s_instance != nullptr) {
			throw std::logic_error("application::App already exists");
		}
		s_instance = app;
	}

	App::InstanceGuard::~InstanceGuard()
	{
		s_instance = nullptr;
	}

	App::App()
		: m_Guard(this)
		, m_Sdl(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)
		, m_Window(kWindowTitle, kWindowWidth, kWindowHeight)
		, m_Renderer(m_Window)
	{
	}

	App::~App() = default;

	App& App::instance()
	{
		assert(s_instance != nullptr && "application::App has not been created");
		return *s_instance;
	}

	void App::Run()
	{
		m_Stop = false;
		while (!m_Stop)
		{
			//loop
			PollEvents();
			m_Renderer.BeginFrame();
			m_Renderer.EndFrame();
		}
	}

	void App::Stop()
	{
		m_Stop = true;
	}

	void App::PollEvents()
	{
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
				Stop();
				break;
			case SDL_EVENT_KEY_DOWN:
				if (event.key.key == SDLK_ESCAPE) {
					Stop();
				}
				break;
			case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
				m_Renderer.Resize(static_cast<uint32_t>(event.window.data1),
				                  static_cast<uint32_t>(event.window.data2));
				break;
			default:
				break;
			}
		}
	}

}
