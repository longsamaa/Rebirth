#pragma once

#include <entt/entity/fwd.hpp>

namespace scene {
	class Scene;

	void UpdateAnimators(entt::registry& registry, float deltaSeconds);
	void DrawSprites(entt::registry& registry, Scene& scene);
}