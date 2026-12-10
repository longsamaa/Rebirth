#include "application/app.hpp"

#include "core/file.hpp"
#include "resource/resource_manager.hpp"
#include "scene/components.hpp"
#include "scene/systems/sprite_system.hpp"
#include "scene/systems/tilemap_system.hpp"

#include <SDL3/SDL.h>

#include <cassert>
#include <stdexcept>
#include <utility>

namespace application {
	namespace {
		constexpr float kTileSize = 16.0f;
		constexpr int kMapWidth = 12;
		constexpr int kMapHeight = 8;

		constexpr size_t kFloorLayer = 0;

		constexpr uint32_t kTestAtlasColumns = 2;
		constexpr uint32_t kTestAtlasRows = 2;
		constexpr uint16_t kTileFloor = 0;
		constexpr uint16_t kTileWall = 1;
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
		, m_Window(m_Config.GetWindowTitle().c_str(), m_Config.GetWindowWidth(), m_Config.GetWindowHeight())
		, m_Renderer(m_Window)
		, m_SpriteProgram(render::ShaderProgram::Load("vs_sprite", "fs_sprite"))
		, m_TextureSampler("s_texColor", bgfx::UniformType::Sampler) {
		m_Scene.AddLayer("floor");
		m_Scene.AddLayer("units");
		m_Scene.GetCamera().SetZoom(static_cast<float>(m_Config.GetCameraZoom()));
		CreateTestScene();
	}

	void App::CreateTestScene()
	{
		resource::ResourceManager& resources = resource::ResourceManager::instance();
		resources.LoadTexture("test_atlas", "textures/test_atlas.png");
		const render::Tileset& tileset = resources.CreateGridTileset("test_tileset", "test_atlas",
			kTestAtlasColumns, kTestAtlasRows);

		scene::Tilemap tilemap;
		tilemap.tileset = &tileset;
		tilemap.width = kMapWidth;
		tilemap.height = kMapHeight;
		tilemap.tileSize = kTileSize;
		tilemap.layer = kFloorLayer;
		tilemap.tiles.resize(static_cast<size_t>(kMapWidth) * kMapHeight);

		for (int y = 0; y < kMapHeight; ++y) {
			for (int x = 0; x < kMapWidth; ++x) {
				const bool isWall = x == 0 || y == 0 || x == kMapWidth - 1 || y == kMapHeight - 1;
				tilemap.tiles[static_cast<size_t>(y) * kMapWidth + x] = isWall ? kTileWall : kTileFloor;
			}
		}

		entt::registry& registry = m_Scene.GetRegistry();
		const entt::entity map = registry.create();
		registry.emplace<scene::Transform>(map, 0.0f, 0.0f);
		registry.emplace<scene::Tilemap>(map, std::move(tilemap));
	}

	App::~App()
	{
		m_Scene.GetRegistry().clear();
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
			Update(deltaSeconds);
			m_Renderer.BeginFrame();
			DrawTestScene();
			m_Renderer.EndFrame();
		}
	}

	void App::Update(float deltaSeconds)
	{
		scene::UpdateAnimators(m_Scene.GetRegistry(), deltaSeconds);
	}

	void App::DrawTestScene()
	{
		const uint32_t width = m_Renderer.Width();
		const uint32_t height = m_Renderer.Height();

		m_Scene.GetCamera().CenterOn(kMapWidth * kTileSize * 0.5f, kMapHeight * kTileSize * 0.5f, width, height);

		m_Scene.BeginLayers();
		scene::DrawTilemaps(m_Scene.GetRegistry(), m_Scene, width, height);
		scene::DrawSprites(m_Scene.GetRegistry(), m_Scene);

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
}