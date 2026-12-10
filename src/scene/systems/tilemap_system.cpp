#include "scene/systems/tilemap_system.hpp"

#include "scene/components.hpp"
#include "scene/scene.hpp"

#include <entt/entity/registry.hpp>

#include <algorithm>
#include <cmath>

namespace scene {
	namespace {
		struct TileRange {
			uint32_t first = 0;
			uint32_t last = 0;
		};

		TileRange visibleRange(float viewMin, float viewMax, float origin, float tileSize, uint32_t count)
		{
			const float first = std::floor((viewMin - origin) / tileSize);
			const float last = std::ceil((viewMax - origin) / tileSize);
			const float maxIndex = static_cast<float>(count);
			return { static_cast<uint32_t>(std::clamp(first, 0.0f, maxIndex)),
			         static_cast<uint32_t>(std::clamp(last, 0.0f, maxIndex)) };
		}
	}

	void DrawTilemaps(entt::registry& registry, Scene& scene, uint32_t viewportWidth, uint32_t viewportHeight)
	{
		const render::Camera2D& camera = scene.GetCamera();
		const float viewLeft = camera.X();
		const float viewTop = camera.Y();
		const float viewRight = viewLeft + static_cast<float>(viewportWidth) / camera.Zoom();
		const float viewBottom = viewTop + static_cast<float>(viewportHeight) / camera.Zoom();

		registry.view<const Transform, const Tilemap>().each(
			[&](const Transform& transform, const Tilemap& tilemap) {
				const render::Tileset* tileset = tilemap.tileset;
				if (tileset == nullptr || !bgfx::isValid(tileset->Texture())
					|| tilemap.tiles.size() < static_cast<size_t>(tilemap.width) * tilemap.height) {
					return;
				}

				const TileRange cols = visibleRange(viewLeft, viewRight, transform.x, tilemap.tileSize, tilemap.width);
				const TileRange rows = visibleRange(viewTop, viewBottom, transform.y, tilemap.tileSize, tilemap.height);
				render::RenderLayer& layer = scene.GetLayer(tilemap.layer);
				const bgfx::TextureHandle texture = tileset->Texture();

				for (uint32_t y = rows.first; y < rows.last; ++y) {
					for (uint32_t x = cols.first; x < cols.last; ++x) {
						const uint16_t tile = tilemap.tiles[static_cast<size_t>(y) * tilemap.width + x];
						if (tile == Tilemap::kEmptyTile || !tileset->Contains(tile)) {
							continue;
						}
						const render::Rectf dst{ transform.x + static_cast<float>(x) * tilemap.tileSize,
						                         transform.y + static_cast<float>(y) * tilemap.tileSize,
						                         tilemap.tileSize, tilemap.tileSize };
						layer.Draw({ texture, dst, tileset->Uv(tile) });
					}
				}
			});
	}
}
