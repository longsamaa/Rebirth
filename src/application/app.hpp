#pragma once
#ifndef _APP_H_
#define _APP_H_
#include <atomic>
#include "config.hpp"
#include "platform/sdl_context.hpp"
#include "platform/window.hpp"
#include "render/core/renderer.hpp"
#include "scene/scene_manager.hpp"

namespace application {
	class App {
	public:
		App();
		~App();

		App(const App&) = delete;
		App& operator=(const App&) = delete;
		App(App&&) = delete;
		App& operator=(App&&) = delete;

		static App& instance();

		void Run();
		void Stop();

		platform::Window& GetWindow();
		render::Renderer& GetRenderer();
		scene::SceneManager& GetScenes();

	private:
		struct InstanceGuard {
			explicit InstanceGuard(App* app);
			~InstanceGuard();
		};

		void PollEvents();
		static App* s_instance;
		AppConfig m_Config;
		InstanceGuard m_Guard;
		platform::SdlContext m_Sdl;
		platform::Window m_Window;
		render::Renderer m_Renderer;
		scene::SceneManager m_SceneManager;
		std::atomic<bool> m_Stop{ false };
	};
}
#endif // !_APP_H_