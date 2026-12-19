#pragma once

#include "camera.hpp"
#include "managers/imgui-manager.hpp"
#include "rendering/frame-buffer.hpp"
#include "rendering/uniform-buffer.hpp"
#include "terrain-spawner.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace TR
{
	class Scene
	{
	public:
		bool Init();
		void Destroy();

		void Run();

		static Scene& GetInstance()
		{
			static Scene scene;
			return scene;
		}

		glm::ivec2 GetFrameBufferSize() const { return mFrameBuffer.GetSize(); }

	private:
		Scene() = default;
		~Scene() = default;

		Scene( const Scene& ) = delete;
		Scene& operator=( const Scene& ) = delete;

		void Update();
		void Render();
		void RenderImGui();

		void UpdateTransformUniformBuffers();
		void UpdateLightingUniformBuffers();
		void UpdateTerrainUniformBuffers();

	private:
		GLFWwindow* mWindow;

		Camera mCamera;

		FrameBuffer mFrameBuffer{};

		UniformBuffer mTransformUB{};
		UniformBuffer mTerrainUB{};
		UniformBuffer mLightingUB{};
		float mTerrainHeightMultiplier{ 1.0f };
		float mTerrainTessellationLevel{ 1.0f };

		Renderer mRenderer{};
		ImGuiManager mImGuiManager{};

		TerrainSpawner mTerrainSpawner{};
	};
}
