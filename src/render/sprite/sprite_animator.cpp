#include "render/sprite/sprite_animator.hpp"

namespace render {
	namespace {
		const Rectf kEmptyUv{ 0.0f, 0.0f, 0.0f, 0.0f };
		constexpr int kMaxStepsPerUpdate = 64;
	}

	SpriteAnimator::SpriteAnimator(const SpriteSheet& sheet)
	{
		SetSheet(sheet);
	}

	void SpriteAnimator::SetSheet(const SpriteSheet& sheet)
	{
		m_Sheet = &sheet;
		PlayAll();
	}

	void SpriteAnimator::PlayAll()
	{
		m_TagName.clear();
		m_From = 0;
		m_To = (m_Sheet != nullptr && m_Sheet->FrameCount() > 0) ? static_cast<uint32_t>(m_Sheet->FrameCount() - 1) : 0;
		m_Direction = AnimationDirection::Forward;
		Restart();
	}

	bool SpriteAnimator::Play(std::string_view tagName, bool restart)
	{
		if (m_Sheet == nullptr) {
			return false;
		}
		if (!restart && m_TagName == tagName) {
			return true;
		}

		const SpriteTag* tag = m_Sheet->FindTag(tagName);
		if (tag == nullptr) {
			return false;
		}

		m_TagName = tag->name;
		m_From = tag->from;
		m_To = tag->to;
		m_Direction = tag->direction;
		Restart();
		return true;
	}

	void SpriteAnimator::Restart()
	{
		m_ElapsedMs = 0.0f;
		m_Finished = false;
		if (m_Direction == AnimationDirection::Reverse) {
			m_Frame = m_To;
			m_Step = -1;
		}
		else {
			m_Frame = m_From;
			m_Step = 1;
		}
	}

	void SpriteAnimator::Update(float deltaSeconds)
	{
		if (m_Sheet == nullptr || m_Sheet->FrameCount() == 0 || m_Paused || m_Finished) {
			return;
		}

		m_ElapsedMs += deltaSeconds * 1000.0f * m_Speed;

		for (int i = 0; i < kMaxStepsPerUpdate; ++i) {
			const float duration = static_cast<float>(m_Sheet->Frame(m_Frame).durationMs);
			if (m_ElapsedMs < duration) {
				return;
			}
			m_ElapsedMs -= duration;
			Advance();
			if (m_Finished) {
				m_ElapsedMs = 0.0f;
				return;
			}
		}
		m_ElapsedMs = 0.0f;
	}

	void SpriteAnimator::Advance()
	{
		if (!m_Looping) {
			const bool atEnd = (m_Direction == AnimationDirection::Forward && m_Frame >= m_To)
				|| (m_Direction == AnimationDirection::Reverse && m_Frame <= m_From)
				|| (m_Direction == AnimationDirection::PingPong && m_Step < 0 && m_Frame <= m_From);
			if (atEnd || m_From == m_To) {
				m_Finished = true;
				return;
			}
		}

		if (m_From == m_To) {
			return;
		}

		switch (m_Direction) {
		case AnimationDirection::Forward:
			m_Frame = (m_Frame >= m_To) ? m_From : m_Frame + 1;
			break;
		case AnimationDirection::Reverse:
			m_Frame = (m_Frame <= m_From) ? m_To : m_Frame - 1;
			break;
		case AnimationDirection::PingPong:
			if (m_Step > 0 && m_Frame >= m_To) {
				m_Step = -1;
			}
			else if (m_Step < 0 && m_Frame <= m_From) {
				m_Step = 1;
			}
			m_Frame = static_cast<uint32_t>(static_cast<int>(m_Frame) + m_Step);
			break;
		}
	}

	const Rectf& SpriteAnimator::CurrentUv() const
	{
		if (m_Sheet == nullptr || m_Sheet->FrameCount() == 0) {
			return kEmptyUv;
		}
		return m_Sheet->Frame(m_Frame).uv;
	}

	bgfx::TextureHandle SpriteAnimator::TextureHandle() const
	{
		if (m_Sheet == nullptr) {
			return BGFX_INVALID_HANDLE;
		}
		return m_Sheet->TextureHandle();
	}

	void SpriteAnimator::SetSpeed(float speed)
	{
		m_Speed = speed;
	}

	void SpriteAnimator::SetPaused(bool paused)
	{
		m_Paused = paused;
	}

	void SpriteAnimator::SetLooping(bool looping)
	{
		m_Looping = looping;
	}

	bool SpriteAnimator::IsLooping() const
	{
		return m_Looping;
	}

	bool SpriteAnimator::IsFinished() const
	{
		return m_Finished;
	}

	uint32_t SpriteAnimator::CurrentFrame() const
	{
		return m_Frame;
	}

	const std::string& SpriteAnimator::CurrentTag() const
	{
		return m_TagName;
	}
}