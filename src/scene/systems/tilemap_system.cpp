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

		TileRange visibleRange(const float& viewMin, const float& viewMax, const float& origin, const float& tileSize, const uint32_t& count)
		{
			const float first = std::floor((viewMin - origin) / tileSize);
			const float last = std::ceil((viewMax - origin) / tileSize);
			const float maxIndex = static_cast<float>(count);
			return { static_cast<uint32_t>(std::clamp(first, 0.0f, maxIndex)),
					 static_cast<uint32_t>(std::clamp(last, 0.0f, maxIndex)) };
		}
	}

	void DrawTilemaps(entt::registry& registry, Scene& scene, const uint32_t& viewportWidth, const uint32_t& viewportHeight)
	{
		const render::Rectf visible = scene.GetCamera().VisibleRect(viewportWidth, viewportHeight);
		const float viewLeft = visible.x;
		const float viewTop = visible.y;
		const float viewRight = visible.x + visible.w;
		const float viewBottom = visible.y + visible.h;

		registry.view<const Transform, const Tilemap>().each(
			[&](const Transform& transform, const Tilemap& tilemap) {
				const render::Tileset* tileset = tilemap.tileset;
				if (tileset == nullptr || !bgfx::isValid(tileset->Texture())
					|| tilemap.tiles.size() < static_cast<size_t>(tilemap.width) * tilemap.height) {
					return;
				}

				const float originX = transform.x - tilemap.anchorX;
				const float originY = transform.y - tilemap.anchorY;
				const TileRange cols = visibleRange(viewLeft, viewRight, originX, tilemap.tileSize, tilemap.width);
				const TileRange rows = visibleRange(viewTop, viewBottom, originY, tilemap.tileSize, tilemap.height);
				render::RenderLayer& layer = scene.GetLayer(tilemap.layer);
				const bgfx::TextureHandle texture = tileset->Texture();

				for (uint32_t y = rows.first; y < rows.last; ++y) {
					for (uint32_t x = cols.first; x < cols.last; ++x) {
						const uint16_t tile = tilemap.tiles[static_cast<size_t>(y) * tilemap.width + x];
						if (tile == Tilemap::kEmptyTile || !tileset->Contains(tile)) {
							continue;
						}
						const render::Rectf dst{ originX + static_cast<float>(x) * tilemap.tileSize,
												 originY + static_cast<float>(y) * tilemap.tileSize,
												 tilemap.tileSize, tilemap.tileSize };
						layer.Draw({ texture, dst, tileset->Uv(tile) });
					}
				}
			});
	}
}