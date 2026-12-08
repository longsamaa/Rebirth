#pragma once

#include "render/camera2d.hpp"
#include "render/render_layer.hpp"

#include <bgfx/bgfx.h>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace scene {

	class Scene {
	public:
		explicit Scene(bgfx::ViewId firstView = 0);
		~Scene();

		Scene(const Scene&) = delete;
		Scene& operator=(const Scene&) = delete;
		Scene(Scene&&) = delete;
		Scene& operator=(Scene&&) = delete;

		render::RenderLayer& AddLayer(const std::string& name);
		render::RenderLayer* FindLayer(std::string_view name);
		render::RenderLayer& GetLayer(size_t index);
		size_t LayerCount() const { return m_Layers.size(); }

		render::Camera2D& GetCamera() { return m_Camera; }
		const render::Camera2D& GetCamera() const { return m_Camera; }

		void BeginLayers();
		void EndLayers(uint32_t viewportWidth, uint32_t viewportHeight,
			bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler);

	private:
		struct LayerEntry {
			std::string name;
			std::unique_ptr<render::RenderLayer> layer;
		};

		bgfx::ViewId m_FirstView;
		std::vector<LayerEntry> m_Layers;
		render::Camera2D m_Camera;
	};

}
