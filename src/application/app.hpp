#pragma once
#ifndef _APP_H_
#define _APP_H_
#include <atomic>

#include "platform/sdl_context.hpp"
#include "platform/window.hpp"
#include "render/renderer.hpp"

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

		platform::Window& GetWindow() { return m_Window; }
		render::Renderer& GetRenderer() { return m_Renderer; }

	private:
		struct InstanceGuard {
			explicit InstanceGuard(App* app);
			~InstanceGuard();
		};

		void PollEvents();

		static App* s_instance;

		InstanceGuard m_Guard;
		platform::SdlContext m_Sdl;
		platform::Window m_Window;
		render::Renderer m_Renderer;
		std::atomic<bool> m_Stop{ false };
	};
}
#endif // !_APP_H_
