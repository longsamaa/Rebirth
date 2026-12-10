#pragma once

#include "render/sprite/sprite_sheet.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace render {
	class SpriteAnimator {
	public:
		SpriteAnimator() = default;
		explicit SpriteAnimator(const SpriteSheet& sheet);

		void SetSheet(const SpriteSheet& sheet);

		bool Play(std::string_view tagName, bool restart = false);
		void PlayAll();
		void Update(float deltaSeconds);

		void SetSpeed(float speed);
		void SetPaused(bool paused);
		void SetLooping(bool looping);

		bool IsLooping() const;
		bool IsFinished() const;

		uint32_t CurrentFrame() const;
		const std::string& CurrentTag() const;
		const Rectf& CurrentUv() const;

		bgfx::TextureHandle TextureHandle() const;

	private:
		void Restart();
		void Advance();

		const SpriteSheet* m_Sheet = nullptr;
		std::string m_TagName;
		uint32_t m_From = 0;
		uint32_t m_To = 0;
		AnimationDirection m_Direction = AnimationDirection::Forward;
		uint32_t m_Frame = 0;
		int m_Step = 1;
		float m_ElapsedMs = 0.0f;
		float m_Speed = 1.0f;
		bool m_Paused = false;
		bool m_Looping = true;
		bool m_Finished = false;
	};
}