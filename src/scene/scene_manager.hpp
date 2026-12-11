#pragma once

#include "scene/scene.hpp"

#include <memory>
#include <vector>

namespace scene {
	class SceneManager {
	public:
		SceneManager();
		~SceneManager();

		SceneManager(const SceneManager&) = delete;
		SceneManager& operator=(const SceneManager&) = delete;
		SceneManager(SceneManager&&) = delete;
		SceneManager& operator=(SceneManager&&) = delete;

		void Push(std::unique_ptr<Scene> scene);
		void Pop();
		void Replace(std::unique_ptr<Scene> scene);
		void Clear();

		Scene* Current();
		const Scene* Current() const;
		size_t Count() const;
		bool Empty() const;

		void Update(float deltaSeconds);
		void Render(const render::Renderer& renderer);

	private:
		enum class Operation {
			Push,
			Pop,
			Replace
		};

		struct PendingChange {
			Operation operation;
			std::unique_ptr<Scene> scene;
		};

		void ApplyPending();
		void PushNow(std::unique_ptr<Scene> scene);
		void PopNow();

		std::vector<std::unique_ptr<Scene>> m_Stack;
		std::vector<PendingChange> m_Pending;
	};
}