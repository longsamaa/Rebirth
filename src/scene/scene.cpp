#include "scene/scene.hpp"
#include "render/core/renderer.hpp"
#include "scene/systems/sprite_system.hpp"
#include "scene/systems/tilemap_system.hpp"
#include <iostream>
#include <stdexcept>

namespace scene {
	Scene::Scene() = default;

	Scene::~Scene() = default;

	render::RenderLayer& Scene::AddLayer(const std::string& name)
	{
		if (FindLayer(name) != nullptr) {
			throw std::invalid_argument("Scene layer already exists: " + name);
		}
		const size_t view = static_cast<size_t>(kFirstView) + m_Layers.size();
		if (view >= bgfx::getCaps()->limits.maxViews) {
			throw std::out_of_range("Scene has no free bgfx view for layer: " + name);
		}

		m_LayerNameToIndex.emplace(name, static_cast<int>(m_Layers.size()));
		m_Layers.push_back({ name, std::make_unique<render::RenderLayer>(static_cast<bgfx::ViewId>(view)) });
		return *m_Layers.back().layer;
	}

	render::RenderLayer* Scene::FindLayer(const std::string& name)
	{
		const auto it = m_LayerNameToIndex.find(name);
		if (it == m_LayerNameToIndex.end()) {
			return nullptr;
		}
		return m_Layers[static_cast<size_t>(it->second)].layer.get();
	}

	render::RenderLayer& Scene::GetLayer(const std::string& name)
	{
		render::RenderLayer* layer = FindLayer(name);
		if (layer == nullptr) {
			throw std::out_of_range("Scene layer not found: " + name);
		}
		return *layer;
	}

	render::RenderLayer& Scene::GetLayer(size_t index)
	{
		return *m_Layers.at(index).layer;
	}

	void Scene::OnEnter()
	{
		int a = 3;
	}

	void Scene::OnExit()
	{}

	void Scene::OnPause()
	{}

	void Scene::OnResume()
	{}

	void Scene::Update(float deltaSeconds)
	{
		UpdateAnimators(m_Registry, deltaSeconds);
	}

	void Scene::Render(const render::Renderer& renderer)
	{
		const uint32_t width = renderer.Width();
		const uint32_t height = renderer.Height();
		BeginLayers();
		DrawTilemaps(m_Registry, *this, width, height);
		DrawSprites(m_Registry, *this);
		EndLayers(width, height, renderer.SpriteProgram(), renderer.TextureSampler());
	}

	void Scene::BeginLayers()
	{
		for (LayerEntry& entry : m_Layers) {
			entry.layer->Begin();
		}
	}

	void Scene::EndLayers(uint32_t viewportWidth, uint32_t viewportHeight,
		bgfx::ProgramHandle program, bgfx::UniformHandle textureSampler)
	{
		m_Camera.UpdateMatrices(viewportWidth, viewportHeight);
		for (LayerEntry& entry : m_Layers) {
			const bgfx::ViewId view = entry.layer->View();
			bgfx::setViewRect(view, 0, 0, bgfx::BackbufferRatio::Equal);
			m_Camera.Apply(view);
			entry.layer->End(program, textureSampler);
		}
	}

	size_t Scene::LayerCount() const
	{
		return m_Layers.size();
	}

	render::Camera2D& Scene::GetCamera()
	{
		return m_Camera;
	}

	const render::Camera2D& Scene::GetCamera() const
	{
		return m_Camera;
	}

	entt::registry& Scene::GetRegistry()
	{
		return m_Registry;
	}

	const entt::registry& Scene::GetRegistry() const
	{
		return m_Registry;
	}
}