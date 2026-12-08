#include "application/app.hpp"

#include "core/file.hpp"

#include <SDL3/SDL.h>

#include <cassert>
#include <stdexcept>

namespace application {

	namespace {
		constexpr const char* kWindowTitle = "Rebirth";
		constexpr int kWindowWidth = 1280;
		constexpr int kWindowHeight = 720;

		constexpr float kTileSize = 16.0f;
		constexpr float kCameraZoom = 4.0f;
		constexpr int kMapWidth = 12;
		constexpr int kMapHeight = 8;

		constexpr size_t kFloorLayer = 0;
		constexpr size_t kUnitLayer = 1;

		constexpr render::Rectf kUvFloor{ 0.0f, 0.0f, 0.5f, 0.5f };
		constexpr render::Rectf kUvWall{ 0.5f, 0.0f, 0.5f, 0.5f };
		constexpr render::Rectf kUvHero{ 0.0f, 0.5f, 0.5f, 0.5f };
		constexpr render::Rectf kUvSlime{ 0.5f, 0.5f, 0.5f, 0.5f };

		render::Rectf tileRect(int gx, int gy)
		{
			return { static_cast<float>(gx) * kTileSize, static_cast<float>(gy) * kTileSize, kTileSize, kTileSize };
		}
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
		, m_SpriteProgram(render::ShaderProgram::Load("vs_sprite", "fs_sprite"))
		, m_TextureSampler("s_texColor", bgfx::UniformType::Sampler)
		, m_TestAtlas(render::Texture::LoadFromFile(core::AssetPath("textures/test_atlas.png")))
		, m_SlimeSheet(render::SpriteSheet::LoadAseprite(core::AssetPath("sprites/slime.aseprite")))
		, m_SlimeAnimator(m_SlimeSheet)
		, m_Scene(render::Renderer::kMainView)
	{
		m_SlimeAnimator.Play("idle");
		m_Scene.AddLayer("floor");
		m_Scene.AddLayer("units");
		m_Scene.GetCamera().SetZoom(kCameraZoom);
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
		uint64_t lastTicks = SDL_GetTicksNS();
		while (!m_Stop)
		{
			//loop
			const uint64_t nowTicks = SDL_GetTicksNS();
			const float deltaSeconds = static_cast<float>(nowTicks - lastTicks) / 1e9f;
			lastTicks = nowTicks;

			PollEvents();
			Update(deltaSeconds);
			m_Renderer.BeginFrame();
			DrawTestScene();
			m_Renderer.EndFrame();
		}
	}

	void App::Update(float deltaSeconds)
	{
		m_SlimeAnimator.Update(deltaSeconds);
	}

	void App::DrawTestScene()
	{
		const uint32_t width = m_Renderer.Width();
		const uint32_t height = m_Renderer.Height();

		m_Scene.GetCamera().CenterOn(kMapWidth * kTileSize * 0.5f, kMapHeight * kTileSize * 0.5f, width, height);

		const bgfx::TextureHandle atlas = m_TestAtlas.Handle();
		render::RenderLayer& floor = m_Scene.GetLayer(kFloorLayer);
		render::RenderLayer& units = m_Scene.GetLayer(kUnitLayer);

		m_Scene.BeginLayers();

		units.Draw({ atlas, tileRect(3, 3), kUvHero });
		units.Draw({ atlas, tileRect(7, 4), kUvSlime });
		units.Draw({ atlas, tileRect(8, 2), kUvSlime, { 255, 120, 120, 255 } });
		units.Draw({ m_SlimeAnimator.TextureHandle(), tileRect(5, 5), m_SlimeAnimator.CurrentUv() });

		for (int y = 0; y < kMapHeight; ++y) {
			for (int x = 0; x < kMapWidth; ++x) {
				const bool isWall = x == 0 || y == 0 || x == kMapWidth - 1 || y == kMapHeight - 1;
				floor.Draw({ atlas, tileRect(x, y), isWall ? kUvWall : kUvFloor });
			}
		}

		m_Scene.EndLayers(width, height, m_SpriteProgram.Handle(), m_TextureSampler.Handle());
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
				} else if (event.key.key == SDLK_1) {
					m_SlimeAnimator.Play("idle");
				} else if (event.key.key == SDLK_2) {
					m_SlimeAnimator.Play("hit");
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
