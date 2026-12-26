#pragma once

#include "camera.hpp"
#include "managers/imgui-manager.hpp"
#include "rendering/frame-buffer.hpp"
#include "rendering/renderer.hpp"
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

		void UpdateCameraUniformBuffer();
		void UpdatePlayerPositionUniformBuffer();

	private:
		GLFWwindow* mWindow;

		Camera mCamera;

		FrameBuffer mFrameBuffer{};

		UniformBuffer mCameraUB{};
		UniformBuffer mPlayerUB{};

		float mTerrainHeightMultiplier{ 1.0f };
		float mMinTerrainTessellationLevel{ 1.0f };
		float mMaxTerrainTessellationLevel{ 10.0f };
		float mMinCameraDistance{ 10.0f };
		float mMaxCameraDistance{ 100.0f };

		glm::vec3 mPlayerPosition{ 0.0f };
		glm::vec3 mPlayerRotation{ 0.0f };
		glm::vec3 mPlayerScale{ 1.0f };

		glm::ivec2 mPlayerGridIndex{ 0, 0 };

		Renderer mRenderer{};
		ImGuiManager mImGuiManager{};

		TerrainSpawner mTerrainSpawner{};
	};
}
