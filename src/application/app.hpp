#pragma once
#ifndef _APP_H_
#define _APP_H_
#include <atomic>

#include "platform/sdl_context.hpp"
#include "platform/window.hpp"
#include "render/camera2d.hpp"
#include "render/render_layer.hpp"
#include "render/renderer.hpp"
#include "render/shader_program.hpp"
#include "render/texture.hpp"
#include "render/uniform.hpp"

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
		void DrawTestScene();

		static App* s_instance;

		InstanceGuard m_Guard;
		platform::SdlContext m_Sdl;
		platform::Window m_Window;
		render::Renderer m_Renderer;
		render::ShaderProgram m_SpriteProgram;
		render::Uniform m_TextureSampler;
		render::Texture m_TestAtlas;
		render::Camera2D m_Camera;
		render::RenderLayer m_WorldLayer;
		std::atomic<bool> m_Stop{ false };
	};
}
#endif // !_APP_H_
