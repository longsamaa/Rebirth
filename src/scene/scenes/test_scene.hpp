#pragma once

#include "scene/scene.hpp"

namespace scene {
	class TestScene : public Scene {
	public:
		explicit TestScene(float cameraZoom);
		~TestScene() override;

		void OnEnter() override;
	};
}
