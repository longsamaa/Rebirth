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

	void Camera2D::CenterOn(float x, float y, uint32_t viewportWidth, uint32_t viewportHeight)
	{
		m_X = x - static_cast<float>(viewportWidth) / m_Zoom * 0.5f;
		m_Y = y - static_cast<float>(viewportHeight) / m_Zoom * 0.5f;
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
		const float snappedX = std::round(m_X * m_Zoom) / m_Zoom;
		const float snappedY = std::round(m_Y * m_Zoom) / m_Zoom;
		bx::mtxTranslate(m_View, -snappedX, -snappedY, 0.0f);
		const float width = static_cast<float>(viewportWidth) / m_Zoom;
		const float height = static_cast<float>(viewportHeight) / m_Zoom;
		bx::mtxOrtho(m_Proj, 0.0f, width, height, 0.0f, -1.0f, 1.0f, 0.0f, bgfx::getCaps()->homogeneousDepth);
	}

	void Camera2D::Apply(bgfx::ViewId view) const
	{
		bgfx::setViewTransform(view, m_View, m_Proj);
	}
}