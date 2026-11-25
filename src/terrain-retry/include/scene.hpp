#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "managers/imgui-manager.hpp"
#include "terrain.hpp"

namespace TR
{

	class Scene
	{
	public:
		bool Init();
		void Destroy();

		void Run();

	private:
		void Update();
		void Render();
		void RenderImGui();

		void RefreshNoise();

	private:
		GLFWwindow* mWindow;

		ImGuiManager mImGuiManager{};

		Terrain mTerrain{};
	};
}
