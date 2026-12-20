#pragma once

#include "rendering/compute-shader.hpp"
#include "rendering/shader-storage-buffer.hpp"
#include "rendering/shader.hpp"
#include "rendering/texture.hpp"
#include "rendering/vertex-array.hpp"

namespace TR
{
	struct LightingProperties;
	struct NoiseProperties;
	struct TerrainProperties;
	class Renderer;
	class UniformBuffer;
}

namespace TR
{

	class Terrain
	{
	public:
		void Init( const TerrainProperties& terrainProperties, const NoiseProperties& noiseProperties );
		void Destroy();

		void Update();
		void Render( const Renderer& renderer, const UniformBuffer& terrainUB, TerrainProperties terrainProperties );
		void RenderImGui();

		void RefreshNoise( const UniformBuffer& noiseUB, glm::uvec2 noiseSize );
		void RefreshPoints( const UniformBuffer& terrainUB, glm::uvec2 patchCount );

		void SetPosition( const glm::vec3& position ) { mTerrainPosition = position; }

	private:
		ComputeShader mTerrainPointGenerator{};
		ShaderStorageBuffer mTerrainPointStorage{};

		ComputeShader mNoiseGenerator{};
		Texture mNoiseStorageTexture{};

		VertexArray mVertexArray{};
		Shader mShader{};

		glm::vec3 mTerrainPosition{ 0.0f };
		glm::vec3 mTerrainRotation{ 0.0f };
		glm::vec3 mTerrainScale{ 1.0f };
	};
}
