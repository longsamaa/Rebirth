#pragma once

#include <bgfx/bgfx.h>

#include <cstdint>

namespace render {

	class Camera2D {
	public:
		void SetPosition(float x, float y);
		void CenterOn(float x, float y, uint32_t viewportWidth, uint32_t viewportHeight);
		void SetZoom(float zoom);

		float X() const { return m_X; }
		float Y() const { return m_Y; }
		float Zoom() const { return m_Zoom; }

		void Apply(bgfx::ViewId view, uint32_t viewportWidth, uint32_t viewportHeight) const;

	private:
		float m_X = 0.0f;
		float m_Y = 0.0f;
		float m_Zoom = 1.0f;
	};

}
