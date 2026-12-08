#pragma once

#include "render/draw_call.hpp"
#include "render/texture.hpp"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace render {

	enum class AnimationDirection : uint8_t {
		Forward,
		Reverse,
		PingPong
	};

	struct SpriteFrame {
		Rectf uv;
		uint32_t durationMs = 100;
	};

	struct SpriteTag {
		std::string name;
		uint32_t from = 0;
		uint32_t to = 0;
		AnimationDirection direction = AnimationDirection::Forward;
	};

	class SpriteSheet {
	public:
		SpriteSheet() = default;

		SpriteSheet(const SpriteSheet&) = delete;
		SpriteSheet& operator=(const SpriteSheet&) = delete;
		SpriteSheet(SpriteSheet&&) noexcept = default;
		SpriteSheet& operator=(SpriteSheet&&) noexcept = default;

		static SpriteSheet LoadAseprite(const std::string& path);

		bgfx::TextureHandle TextureHandle() const { return m_Texture.Handle(); }
		uint32_t FrameWidth() const { return m_FrameWidth; }
		uint32_t FrameHeight() const { return m_FrameHeight; }

		size_t FrameCount() const { return m_Frames.size(); }
		const SpriteFrame& Frame(size_t index) const { return m_Frames.at(index); }

		const std::vector<SpriteTag>& Tags() const { return m_Tags; }
		const SpriteTag* FindTag(std::string_view name) const;

	private:
		Texture m_Texture;
		uint32_t m_FrameWidth = 0;
		uint32_t m_FrameHeight = 0;
		std::vector<SpriteFrame> m_Frames;
		std::vector<SpriteTag> m_Tags;
	};

}
