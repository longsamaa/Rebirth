#include "scene/systems/sprite_system.hpp"

#include "render/sprite/sprite_animator.hpp"
#include "scene/components.hpp"
#include "scene/scene.hpp"

#include <entt/entity/registry.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

namespace scene {
	namespace {
		struct SortedCall {
			size_t layer;
			float y;
			render::DrawCall call;
		};

		render::DrawCall makeDrawCall(const Transform& transform, const Sprite& sprite)
		{
			render::Rectf uv = sprite.uv;
			float anchorX = sprite.anchorX;
			if (sprite.flipX) {
				uv.x += uv.w;
				uv.w = -uv.w;
				anchorX = sprite.width - sprite.anchorX;
			}
			const float s = sprite.scale;
			const render::Rectf dst{ std::round(transform.x - anchorX * s), std::round(transform.y - sprite.anchorY * s),
									 sprite.width * s, sprite.height * s };
			return { sprite.texture, dst, uv, sprite.tint };
		}
	}

	void UpdateAnimators(entt::registry& registry, float deltaSeconds)
	{
		registry.view<render::SpriteAnimator, Sprite>().each(
			[deltaSeconds](render::SpriteAnimator& animator, Sprite& sprite) {
				animator.Update(deltaSeconds);
				sprite.texture = animator.TextureHandle();
				sprite.uv = animator.CurrentUv();
			});
	}

	void DrawSprites(entt::registry& registry, Scene& scene)
	{
		std::vector<SortedCall> calls;
		registry.view<const Transform, const Sprite>().each(
			[&calls](const Transform& transform, const Sprite& sprite) {
				if (!sprite.visible || !bgfx::isValid(sprite.texture)) {
					return;
				}
				calls.push_back({ sprite.layer, transform.y, makeDrawCall(transform, sprite) });
			});

		std::stable_sort(calls.begin(), calls.end(), [](const SortedCall& a, const SortedCall& b) {
			if (a.layer != b.layer) {
				return a.layer < b.layer;
			}
			return a.y < b.y;
			});

		for (const SortedCall& entry : calls) {
			scene.GetLayer(entry.layer).Draw(entry.call);
		}
	}
}