#pragma once
#ifndef _APP_H_
#define _APP_H_
#include <atomic>

#include "platform/sdl_context.hpp"
#include "platform/window.hpp"
#include "render/renderer.hpp"
#include "render/shader_program.hpp"
#include "render/sprite_animator.hpp"
#include "render/sprite_sheet.hpp"
#include "render/texture.hpp"
#include "render/uniform.hpp"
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

		platform::Window& GetWindow() { return m_Window; }
		render::Renderer& GetRenderer() { return m_Renderer; }

	private:
		struct InstanceGuard {
			explicit InstanceGuard(App* app);
			~InstanceGuard();
		};

		void PollEvents();
		void Update(float deltaSeconds);
		void DrawTestScene();

		static App* s_instance;

		InstanceGuard m_Guard;
		platform::SdlContext m_Sdl;
		platform::Window m_Window;
		render::Renderer m_Renderer;
		render::ShaderProgram m_SpriteProgram;
		render::Uniform m_TextureSampler;
		render::Texture m_TestAtlas;
		render::SpriteSheet m_SlimeSheet;
		render::SpriteAnimator m_SlimeAnimator;
		scene::Scene m_Scene;
		std::atomic<bool> m_Stop{ false };
	};
}
#endif // !_APP_H_
