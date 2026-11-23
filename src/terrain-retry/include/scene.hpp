#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "managers/imgui-manager.hpp"
#include "rendering/compute-shader.hpp"
#include "rendering/texture.hpp"

namespace TR
{
	struct NoiseProperties
	{
		unsigned int mGridW{ 10 }, mGridH{ 10 };

		unsigned int mOctaves{ 8 };
		float mFrequency{ 1.0f };
		float mLacunarity{ 2.0f };
		float mGain{ 0.4f };

		float mMaxHeight{ 1.0f };

		float mXOffset{ 0.0f };
		float mYOffset{ 0.0f };
	};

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

		NoiseProperties mNoiseProperties;

		ComputeShader mComputeShader{};
		Texture mTexture{};
	};
}
