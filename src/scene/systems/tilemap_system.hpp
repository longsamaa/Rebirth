#pragma once

#include <entt/entity/fwd.hpp>

#include <cstdint>

namespace scene {
	class Scene;
	void DrawTilemaps(entt::registry& registry, Scene& scene, const uint32_t& viewportWidth, const uint32_t& viewportHeight);
}