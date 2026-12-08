#pragma once

#include <cstdint>

namespace platform {
	class Window;
}

namespace render {

	class Renderer {
	public:
		static constexpr uint16_t kMainView = 0;

		explicit Renderer(const platform::Window& window);
		~Renderer();

		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;
		Renderer(Renderer&&) = delete;
		Renderer& operator=(Renderer&&) = delete;

		void Resize(uint32_t width, uint32_t height);
		void BeginFrame();
		void EndFrame();

		uint32_t Width() const { return m_Width; }
		uint32_t Height() const { return m_Height; }

	private:
		uint32_t m_Width = 0;
		uint32_t m_Height = 0;
		uint32_t m_ResetFlags = 0;
	};

}
