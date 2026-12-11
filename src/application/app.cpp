#include "application/app.hpp"

#include "resource/resource_manager.hpp"
#include "scene/scenes/test_scene.hpp"

#include <SDL3/SDL.h>

#include <cassert>
#include <memory>
#include <stdexcept>

namespace application {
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
		, m_Window(m_Config.GetWindowTitle().c_str(), m_Config.GetWindowWidth(), m_Config.GetWindowHeight())
		, m_Renderer(m_Window) {
		m_SceneManager.Push(std::make_unique<scene::TestScene>(static_cast<float>(m_Config.GetCameraZoom())));
	}

	App::~App()
	{
		m_SceneManager.Clear();
		resource::ResourceManager::instance().Clear();
	}

	App& App::instance()
	{
		assert(s_instance != nullptr && "application::App has not been created");
		return *s_instance;
	}

	void App::Run()
	{
		m_Stop = false;
		uint64_t lastTicks = SDL_GetTicksNS();
		while (!m_Stop)
		{
			//loop
			const uint64_t nowTicks = SDL_GetTicksNS();
			const float deltaSeconds = static_cast<float>(nowTicks - lastTicks) / 1e9f;
			lastTicks = nowTicks;
			PollEvents();
			m_SceneManager.Update(deltaSeconds);
			m_Renderer.BeginFrame();
			m_SceneManager.Render(m_Renderer);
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

	platform::Window& App::GetWindow()
	{
		return m_Window;
	}

	render::Renderer& App::GetRenderer()
	{
		return m_Renderer;
	}

	scene::SceneManager& App::GetScenes()
	{
		return m_SceneManager;
	}
}