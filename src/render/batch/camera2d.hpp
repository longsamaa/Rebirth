#pragma once

#include "render/batch/draw_call.hpp"

#include <bgfx/bgfx.h>

#include <cstdint>

namespace render {
	class Camera2D {
	public:
		void SetPosition(float x, float y);
		void SetZoom(float zoom);

		float X() const;
		float Y() const;
		float Zoom() const;

		Rectf VisibleRect(uint32_t viewportWidth, uint32_t viewportHeight) const;

		const float* View() const;
		const float* Proj() const;

		void UpdateMatrices(uint32_t viewportWidth, uint32_t viewportHeight);
		void Apply(bgfx::ViewId view) const;

	private:
		float m_X = 0.0f;
		float m_Y = 0.0f;
		float m_Zoom = 1.0f;
		float m_View[16]{};
		float m_Proj[16]{};
	};
}