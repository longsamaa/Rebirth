#include "application/config.hpp"

#include <utility>

namespace application {
	int AppConfig::GetWindowWidth() const
	{
		return m_WindowWidth;
	}

	int AppConfig::GetWindowHeight() const
	{
		return m_WindowHeight;
	}

	int AppConfig::GetCameraZoom() const
	{
		return m_CameraZoom;
	}

	const std::string& AppConfig::GetWindowTitle() const
	{
		return m_WindowTitle;
	}

	void AppConfig::SetWindowWidth(int width)
	{
		m_WindowWidth = width;
	}

	void AppConfig::SetWindowHeight(int height)
	{
		m_WindowHeight = height;
	}

	void AppConfig::SetCameraZoom(int zoom)
	{
		m_CameraZoom = zoom;
	}

	void AppConfig::SetWindowTitle(std::string title)
	{
		m_WindowTitle = std::move(title);
	}
}