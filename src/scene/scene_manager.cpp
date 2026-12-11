#include "scene/scene_manager.hpp"

#include <stdexcept>
#include <utility>

namespace scene {
	SceneManager::SceneManager() = default;

	SceneManager::~SceneManager()
	{
		Clear();
	}

	void SceneManager::Push(std::unique_ptr<Scene> scene)
	{
		if (scene == nullptr) {
			throw std::invalid_argument("SceneManager::Push received a null scene");
		}
		m_Pending.push_back({ Operation::Push, std::move(scene) });
	}

	void SceneManager::Pop()
	{
		m_Pending.push_back({ Operation::Pop, nullptr });
	}

	void SceneManager::Replace(std::unique_ptr<Scene> scene)
	{
		if (scene == nullptr) {
			throw std::invalid_argument("SceneManager::Replace received a null scene");
		}
		m_Pending.push_back({ Operation::Replace, std::move(scene) });
	}

	void SceneManager::Clear()
	{
		m_Pending.clear();
		while (!m_Stack.empty()) {
			PopNow();
		}
	}

	Scene* SceneManager::Current()
	{
		return m_Stack.empty() ? nullptr : m_Stack.back().get();
	}

	const Scene* SceneManager::Current() const
	{
		return m_Stack.empty() ? nullptr : m_Stack.back().get();
	}

	size_t SceneManager::Count() const
	{
		return m_Stack.size();
	}

	bool SceneManager::Empty() const
	{
		return m_Stack.empty();
	}

	void SceneManager::Update(float deltaSeconds)
	{
		ApplyPending();
		if (Scene* scene = Current()) {
			scene->Update(deltaSeconds);
		}
	}

	void SceneManager::Render(const render::Renderer& renderer)
	{
		if (Scene* scene = Current()) {
			scene->Render(renderer);
		}
	}

	void SceneManager::ApplyPending()
	{
		std::vector<PendingChange> changes = std::move(m_Pending);
		m_Pending.clear();

		for (PendingChange& change : changes) {
			switch (change.operation) {
			case Operation::Push:
				PushNow(std::move(change.scene));
				break;
			case Operation::Pop:
				PopNow();
				break;
			case Operation::Replace:
				if (!m_Stack.empty()) {
					m_Stack.back()->OnExit();
					m_Stack.pop_back();
				}
				m_Stack.push_back(std::move(change.scene));
				m_Stack.back()->OnEnter();
				break;
			}
		}
	}

	void SceneManager::PushNow(std::unique_ptr<Scene> scene)
	{
		if (Scene* top = Current()) {
			top->OnPause();
		}
		m_Stack.push_back(std::move(scene));
		m_Stack.back()->OnEnter();
	}

	void SceneManager::PopNow()
	{
		if (m_Stack.empty()) {
			return;
		}
		m_Stack.back()->OnExit();
		m_Stack.pop_back();
		if (Scene* top = Current()) {
			top->OnResume();
		}
	}
}