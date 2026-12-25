#pragma once

#include "noise-properties.hpp"
#include "rendering/uniform-buffer.hpp"
#include "terrain-properties.hpp"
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

		void SetPlayerGridIndex( const glm::ivec2& newPlayerIndex );

		const TerrainProperties& GetTerrainProperties() const { return mTerrainProperties; }
		const NoiseProperties& GetNoiseProperties() const { return mNoiseProperties; }

	private:
		void UpdateTerrainUniformBuffer();
		void UpdateNoiseUniformBuffer();

	private:
		std::vector<Terrain> mTerrains{};

		UniformBuffer mTransformUB{};
		UniformBuffer mLightingUB{};

		TerrainProperties mTerrainProperties{};
		NoiseProperties mNoiseProperties{};

		UniformBuffer mTerrainUB{};
		UniformBuffer mNoiseUB{};

		glm::vec3 mTerrainPosition{};
		glm::vec3 mTerrainRotation{};
		glm::vec3 mTerrainScale{ 1.0f };

		std::vector<glm::vec2> mTerrainOffsets;
	};
}
