#include "scene/scenes/test_scene.hpp"

#include "resource/resource_manager.hpp"
#include "scene/components.hpp"

#include <utility>

namespace scene {
	namespace {
		constexpr const char* kAtlasName = "dungeon";
		constexpr const char* kAtlasPath = "textures/dungeon_tileset.png";
		constexpr uint32_t kAtlasColumns = 8;
		constexpr uint32_t kAtlasRows = 4;

		constexpr float kTileSize = 16.0f;
		constexpr uint32_t kMapTiles = 3;
		constexpr uint16_t kTileId = 0;
		constexpr size_t kFloorLayer = 0;
	}

	TestScene::TestScene(float cameraZoom)
	{
		AddLayer("floor");
		AddLayer("decor");
		AddLayer("units");
		GetCamera().SetZoom(cameraZoom);
	}

	TestScene::~TestScene() = default;

	void TestScene::OnEnter()
	{
		resource::ResourceManager& resources = resource::ResourceManager::instance();
		resources.LoadTexture(kAtlasName, kAtlasPath);
		const render::Tileset* tileset = resources.FindTileset(kAtlasName);
		if (tileset == nullptr) {
			tileset = &resources.CreateGridTileset(kAtlasName, kAtlasName, kAtlasColumns, kAtlasRows);
		}

		const float size = kTileSize * static_cast<float>(kMapTiles);

		Tilemap tilemap;
		tilemap.tileset = tileset;
		tilemap.width = kMapTiles;
		tilemap.height = kMapTiles;
		tilemap.tileSize = kTileSize;
		tilemap.anchorX = size * 0.5f;
		tilemap.anchorY = size * 0.5f;
		tilemap.layer = kFloorLayer;
		tilemap.tiles.assign(static_cast<size_t>(kMapTiles) * kMapTiles, kTileId);

		entt::registry& registry = GetRegistry();
		const entt::entity entity = registry.create();
		registry.emplace<Transform>(entity, 0.0f, 0.0f);
		registry.emplace<Tilemap>(entity, std::move(tilemap));

		GetCamera().SetPosition(0.0f, 0.0f);
	}
}
