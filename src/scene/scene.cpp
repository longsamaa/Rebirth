#include "scene/scene.hpp"

#include <stdexcept>

namespace scene {

	Scene::Scene(bgfx::ViewId firstView)
		: m_FirstView(firstView)
	{
	}

	Scene::~Scene() = default;

	render::RenderLayer& Scene::AddLayer(const std::string& name)
	{
		if (FindLayer(name) != nullptr) {
			throw std::invalid_argument("Scene layer already exists: " + name);
		}

		const size_t view = static_cast<size_t>(m_FirstView) + m_Layers.size();
		if (view >= bgfx::getCaps()->limits.maxViews) {
			throw std::out_of_range("Scene has no free bgfx view for layer: " + name);
		}

		m_Layers.push_back({ name, std::make_unique<render::RenderLayer>(static_cast<bgfx::ViewId>(view)) });
		return *m_Layers.back().layer;
	}

	render::RenderLayer* Scene::FindLayer(std::string_view name)
	{
		for (LayerEntry& entry : m_Layers) {
			if (entry.name == name) {
				return entry.layer.get();
			}
		}
		return nullptr;
	}

	render::RenderLayer& Scene::GetLayer(size_t index)
	{
		return *m_Layers.at(index).layer;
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
		for (LayerEntry& entry : m_Layers) {
			const bgfx::ViewId view = entry.layer->View();
			bgfx::setViewRect(view, 0, 0, bgfx::BackbufferRatio::Equal);
			m_Camera.Apply(view, viewportWidth, viewportHeight);
			entry.layer->End(program, textureSampler);
		}
	}

}
