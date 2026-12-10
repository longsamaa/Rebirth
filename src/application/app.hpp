#pragma once
#ifndef _APP_H_
#define _APP_H_
#include <atomic>
#include "config.hpp"
#include "platform/sdl_context.hpp"
#include "platform/window.hpp"
#include "render/core/renderer.hpp"
#include "render/resources/shader_program.hpp"
#include "render/resources/uniform.hpp"
#include "scene/scene.hpp"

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

	private:
		struct InstanceGuard {
			explicit InstanceGuard(App* app);
			~InstanceGuard();
		};

		void PollEvents();
		void Update(float deltaSeconds);
		void CreateTestScene();
		void DrawTestScene();
		static App* s_instance;
		AppConfig m_Config;
		InstanceGuard m_Guard;
		platform::SdlContext m_Sdl;
		platform::Window m_Window;
		render::Renderer m_Renderer;
		render::ShaderProgram m_SpriteProgram;
		render::Uniform m_TextureSampler;
		scene::Scene m_Scene;
		std::atomic<bool> m_Stop{ false };
	};
}
#endif // !_APP_H_