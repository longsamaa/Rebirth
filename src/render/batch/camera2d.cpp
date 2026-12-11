#include "render/batch/camera2d.hpp"

#include <bx/math.h>

#include <algorithm>
#include <cmath>

namespace render {
	void Camera2D::SetPosition(float x, float y)
	{
		m_X = x;
		m_Y = y;
	}

	void Camera2D::SetZoom(float zoom)
	{
		m_Zoom = std::max(zoom, 0.01f);
	}

	float Camera2D::X() const
	{
		return m_X;
	}

	float Camera2D::Y() const
	{
		return m_Y;
	}

	float Camera2D::Zoom() const
	{
		return m_Zoom;
	}

	Rectf Camera2D::VisibleRect(uint32_t viewportWidth, uint32_t viewportHeight) const
	{
		const float width = static_cast<float>(viewportWidth) / m_Zoom;
		const float height = static_cast<float>(viewportHeight) / m_Zoom;
		return { m_X - width * 0.5f, m_Y - height * 0.5f, width, height };
	}

	const float* Camera2D::View() const
	{
		return m_View;
	}

	const float* Camera2D::Proj() const
	{
		return m_Proj;
	}

	void Camera2D::UpdateMatrices(uint32_t viewportWidth, uint32_t viewportHeight)
	{
		const Rectf visible = VisibleRect(viewportWidth, viewportHeight);
		const float snappedLeft = std::round(visible.x * m_Zoom) / m_Zoom;
		const float snappedTop = std::round(visible.y * m_Zoom) / m_Zoom;
		bx::mtxTranslate(m_View, -snappedLeft, -snappedTop, 0.0f);
		bx::mtxOrtho(m_Proj, 0.0f, visible.w, visible.h, 0.0f, -1.0f, 1.0f, 0.0f, bgfx::getCaps()->homogeneousDepth);
	}

	void Camera2D::Apply(bgfx::ViewId view) const
	{
		bgfx::setViewTransform(view, m_View, m_Proj);
	}
}