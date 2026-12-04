#pragma once

#include "rendering/compute-shader.hpp"
#include "rendering/renderer.hpp"
#include "rendering/shader-storage-buffer.hpp"
#include "rendering/shader.hpp"
#include "rendering/texture.hpp"
#include "rendering/uniform-buffer.hpp"
#include "rendering/vertex-array.hpp"

namespace TR
{
	struct TerrainProperties
	{
		unsigned int mGridW{ 100 }, mGridH{ 100 };

		unsigned int mOctaves{ 8 };
		float mFrequency{ 1.0f };
		float mLacunarity{ 2.0f };
		float mGain{ 0.4f };
		float mDisplacementAmount{ 0.0f };

		float mMaxHeight{ 100.0f };

		float mXOffset{ 0.0f };
		float mYOffset{ 0.0f };

		float mZoom{ 2.0f };
	};

	class Terrain
	{
	public:
		void Init();
		void Destroy();

		void Update();
		void Render();
		void RenderImGui();

	private:
		void RefreshNoise();
		void RefreshPoints();

	private:
		ComputeShader mTerrainPointGenerator{};
		ShaderStorageBuffer mTerrainPointStorage{};
		ShaderStorageBuffer mTerrainIndicesStorage{};

		ComputeShader mNoiseGenerator{};
		Texture mNoiseStorageTexture{};

		TerrainProperties mTerrainProperties;

		UniformBuffer mTransformationMtxUniformBuffer;
		VertexArray mVertexArray{};
		Shader mShader{};

		Renderer mRenderer{};

		glm::vec3 mTerrainPosition{};
		glm::vec3 mTerrainRotation{};
	};
}
