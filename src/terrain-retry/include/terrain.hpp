#pragma once

#include "rendering/compute-shader.hpp"
#include "rendering/renderer.hpp"
#include "rendering/shader-storage-buffer.hpp"
#include "rendering/shader.hpp"
#include "rendering/texture.hpp"
#include "rendering/vertex-array.hpp"

namespace TR
{
	struct LightingProperties;
}

namespace TR
{
	struct TerrainProperties
	{
		unsigned int mTerrainWidth{ 100 }, mTerrainHeight{ 100 };
		unsigned int mNoiseWidth{ 100 }, mNoiseHeight{ 100 };

		unsigned int mOctaves{ 8 };
		float mFrequency{ 1.0f };
		float mLacunarity{ 2.0f };
		float mGain{ 0.4f };

		float mMaxHeight{ 100.0f };

		float mXOffset{ 0.0f };
		float mYOffset{ 0.0f };

		float mZoom{ 2.0f };

		glm::vec3 mTerrainSize{ 1.0f };
	};

	class Terrain
	{
	public:
		void Init( const TerrainProperties& properties );
		void Destroy();

		void Update();
		void Render( const Renderer& renderer, const LightingProperties& lightingProperties );
		void RenderImGui();

		void UpdateTerrainProperties( const TerrainProperties& newTerrainProperties ) { mTerrainProperties = newTerrainProperties; }

		void RefreshNoise();
		void RefreshPoints();

		void SetPosition( const glm::vec3& position ) { mTerrainPosition = position; }

	private:
		ComputeShader mTerrainPointGenerator{};
		ShaderStorageBuffer mTerrainPointStorage{};
		ShaderStorageBuffer mTerrainIndicesStorage{};

		ComputeShader mNoiseGenerator{};
		Texture mNoiseStorageTexture{};

		TerrainProperties mTerrainProperties;

		VertexArray mVertexArray{};
		Shader mShader{};

		glm::vec3 mTerrainPosition{ 0.0f };
		glm::vec3 mTerrainRotation{ 0.0f };
		glm::vec3 mTerrainScale{ 1.0f };
	};
}
