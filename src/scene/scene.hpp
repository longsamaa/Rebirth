#pragma once

#include "render/batch/camera2d.hpp"
#include "render/batch/render_layer.hpp"
#include <bgfx/bgfx.h>
#include <entt/entity/registry.hpp>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>

namespace render {
	class Renderer;
}

namespace scene {
	class Scene {
	public:
		static constexpr bgfx::ViewId kFirstView = 1;

		Scene();
		virtual ~Scene();

		Scene(const Scene&) = delete;
		Scene& operator=(const Scene&) = delete;
		Scene(Scene&&) = delete;
		Scene& operator=(Scene&&) = delete;

		render::RenderLayer& AddLayer(const std::string& name);
		render::RenderLayer* FindLayer(const std::string& name);
		render::RenderLayer& GetLayer(size_t index);
		render::RenderLayer& GetLayer(const std::string& name);
		size_t LayerCount() const;

		render::Camera2D& GetCamera();
		const render::Camera2D& GetCamera() const;

		entt::registry& GetRegistry();
		const entt::registry& GetRegistry() const;

		virtual void OnEnter();
		virtual void OnExit();
		virtual void OnPause();
		virtual void OnResume();

		virtual void Update(float deltaSeconds);
		virtual void Render(const render::Renderer& renderer);

	protected:
		void BeginLayers();
		void EndLayers(uint32_t viewportWidth, uint32_t viewportHeight,
			bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler);

	private:
		struct LayerEntry {
			std::string name;
			std::unique_ptr<render::RenderLayer> layer;
		};
		std::vector<LayerEntry> m_Layers;
		std::unordered_map<std::string, int> m_LayerNameToIndex;
		render::Camera2D m_Camera;
		entt::registry m_Registry;
	};
}