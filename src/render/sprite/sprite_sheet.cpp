#include "render/sprite/sprite_sheet.hpp"

#include "core/file.hpp"

#include <cute_aseprite.h>
#include <spdlog/spdlog.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>

namespace render {
	namespace {
		constexpr uint32_t kFramePadding = 1;

		struct AseDeleter {
			void operator()(ase_t* ase) const { cute_aseprite_free(ase); }
		};

		AnimationDirection toDirection(ase_animation_direction_t direction)
		{
			switch (direction) {
			case ASE_ANIMATION_DIRECTION_BACKWORDS:
				return AnimationDirection::Reverse;
			case ASE_ANIMATION_DIRECTION_PINGPONG:
				return AnimationDirection::PingPong;
			default:
				return AnimationDirection::Forward;
			}
		}
	}

	SpriteSheet SpriteSheet::LoadAseprite(const std::string& path)
	{
		const std::vector<uint8_t> bytes = core::ReadFileBytes(path);
		std::unique_ptr<ase_t, AseDeleter> ase(
			cute_aseprite_load_from_memory(bytes.data(), static_cast<int>(bytes.size()), nullptr));
		if (!ase || ase->frame_count <= 0 || ase->w <= 0 || ase->h <= 0) {
			throw std::runtime_error("Cannot load aseprite file: " + path);
		}

		const uint32_t frameW = static_cast<uint32_t>(ase->w);
		const uint32_t frameH = static_cast<uint32_t>(ase->h);
		const uint32_t frameCount = static_cast<uint32_t>(ase->frame_count);
		const uint32_t columns = static_cast<uint32_t>(std::ceil(std::sqrt(static_cast<double>(frameCount))));
		const uint32_t rows = (frameCount + columns - 1) / columns;
		const uint32_t cellW = frameW + kFramePadding;
		const uint32_t cellH = frameH + kFramePadding;
		const uint32_t atlasW = columns * cellW;
		const uint32_t atlasH = rows * cellH;

		std::vector<ase_color_t> atlas(static_cast<size_t>(atlasW) * atlasH, ase_color_t{ 0, 0, 0, 0 });

		SpriteSheet sheet;
		sheet.m_FrameWidth = frameW;
		sheet.m_FrameHeight = frameH;
		sheet.m_Frames.reserve(frameCount);

		for (uint32_t i = 0; i < frameCount; ++i) {
			const ase_frame_t& frame = ase->frames[i];
			const uint32_t ox = (i % columns) * cellW;
			const uint32_t oy = (i / columns) * cellH;

			for (uint32_t y = 0; y < frameH; ++y) {
				std::memcpy(&atlas[static_cast<size_t>(oy + y) * atlasW + ox],
					&frame.pixels[static_cast<size_t>(y) * frameW],
					frameW * sizeof(ase_color_t));
			}

			SpriteFrame sf;
			sf.uv = {
				static_cast<float>(ox) / static_cast<float>(atlasW),
				static_cast<float>(oy) / static_cast<float>(atlasH),
				static_cast<float>(frameW) / static_cast<float>(atlasW),
				static_cast<float>(frameH) / static_cast<float>(atlasH)
			};
			sf.durationMs = static_cast<uint32_t>(std::max(frame.duration_milliseconds, 1));
			sheet.m_Frames.push_back(sf);
		}

		for (int i = 0; i < ase->tag_count; ++i) {
			const ase_tag_t& tag = ase->tags[i];
			SpriteTag st;
			st.name = tag.name != nullptr ? tag.name : "";
			st.from = static_cast<uint32_t>(std::clamp(tag.from_frame, 0, ase->frame_count - 1));
			st.to = static_cast<uint32_t>(std::clamp(tag.to_frame, 0, ase->frame_count - 1));
			st.direction = toDirection(tag.loop_animation_direction);
			sheet.m_Tags.push_back(std::move(st));
		}

		sheet.m_Texture = Texture::CreateRgba8(atlasW, atlasH, atlas.data(), path);

		spdlog::info("Aseprite loaded: {} ({} frames {}x{}, {} tags, atlas {}x{})",
			path, frameCount, frameW, frameH, sheet.m_Tags.size(), atlasW, atlasH);
		return sheet;
	}

	const SpriteTag* SpriteSheet::FindTag(std::string_view name) const
	{
		for (const SpriteTag& tag : m_Tags) {
			if (tag.name == name) {
				return &tag;
			}
		}
		return nullptr;
	}

	bgfx::TextureHandle SpriteSheet::TextureHandle() const
	{
		return m_Texture.Handle();
	}

	uint32_t SpriteSheet::FrameWidth() const
	{
		return m_FrameWidth;
	}

	uint32_t SpriteSheet::FrameHeight() const
	{
		return m_FrameHeight;
	}

	size_t SpriteSheet::FrameCount() const
	{
		return m_Frames.size();
	}

	const SpriteFrame& SpriteSheet::Frame(size_t index) const
	{
		return m_Frames.at(index);
	}

	const std::vector<SpriteTag>& SpriteSheet::Tags() const
	{
		return m_Tags;
	}
}