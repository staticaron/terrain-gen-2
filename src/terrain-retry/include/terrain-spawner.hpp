#pragma once

#include "lighting-properties.hpp"
#include "rendering/uniform-buffer.hpp"
#include "terrain.hpp"

namespace TR
{
	class TerrainSpawner
	{
	public:
		void Init();
		void Destroy();

		void Update();
		void Render( const Renderer& renderer );
		void RenderImGui();

	private:
		void PrepareUniformBuffers();

	private:
		std::vector<Terrain> mTerrains{};

		TerrainProperties mTerrainProperties{};

		UniformBuffer mTransformUB{};
		UniformBuffer mLightingUB{};

		LightingProperties mLightingProperties{};

		glm::vec3 mTerrainPosition{};
		glm::vec3 mTerrainRotation{};
		glm::vec3 mTerrainScale{ 1.0f };

		glm::vec3 mCameraPosition{ -5000.0f, 0.0f, -15000.0f };
		glm::vec3 mCameraRotation{ .76f, 0.0f, 0.0f };
		glm::vec3 mCameraScale{ 1.0f };
	};
}
