#ifndef _APP_CONFIG_HPP_
#define _APP_CONFIG_HPP_
#include <string>
namespace application {
	class AppConfig {
	public:
		int GetWindowWidth() const;
		int GetWindowHeight() const;
		int GetCameraZoom() const;
		const std::string& GetWindowTitle() const;
		void SetWindowWidth(int width);
		void SetWindowHeight(int height);
		void SetCameraZoom(int zoom);
		void SetWindowTitle(std::string title);

	private:
		int m_WindowWidth{ 1280 };
		int m_WindowHeight{ 720 };
		int m_CameraZoom{ 3 };
		std::string m_WindowTitle{ "Rebirth" };
	};
}
#endif // !_APP_CONFIG_HPP_