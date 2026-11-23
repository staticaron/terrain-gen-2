#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "rendering/compute-shader.hpp"
#include "rendering/shader-storage-buffer.hpp"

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

	private:
		GLFWwindow* mWindow;

		ComputeShader mComputeShader;
		ShaderStorageBuffer mShaderStorageBuffer;
	};
}
