#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace TR
{
	class ImGuiManager
	{
	public:
		void Init( GLFWwindow* window );
		void Destroy();

		void StartFrame();
		void RenderFrame();

	private:
	private:
		unsigned int mRendererID{};
	};
}
