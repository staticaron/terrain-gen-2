#include "terrain.hpp"

#include "lighting-properties.hpp"
#include "primitives/vertex.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>

#include <glad/glad.h>
#include <imgui.h>

namespace TR
{
	void Terrain::Init( const TerrainProperties& properties )
	{
		mTerrainProperties = properties;

		// Generate the Noise Texture
		//
		//
		mNoiseGenerator.Init( RESOURCE_DIR "shaders/noise-gen.compute.glsl" );
		mNoiseStorageTexture.Create( mTerrainProperties.mGridW + 1, mTerrainProperties.mGridH + 1, nullptr );

		RefreshNoise();

		// Generate the terrain points based on the noise texture
		//
		//
		mTerrainPointGenerator.Init( RESOURCE_DIR "shaders/terrain-point.compute.glsl" );

		// 4  * float * 4   * 100 = 4 * 4 * 100 = 1600
		// 6 * unsigned int * 100 = 6 * 4 * 100 = 2000
		mTerrainPointStorage.Init( nullptr, mTerrainProperties.mGridW * mTerrainProperties.mGridH * 4, sizeof( Vertex ) );
		mTerrainIndicesStorage.Init( nullptr, mTerrainProperties.mGridW * mTerrainProperties.mGridH * 6, sizeof( unsigned ) );

		RefreshPoints();

		mVertexArray.Init();

		mShader.Init( RESOURCE_DIR "shaders/terrain.vert.glsl", RESOURCE_DIR "shaders/terrain.frag.glsl" );
		mShader.SetUniform<glm::mat4>( "uModel", glm::mat4{ 1.0f } );

		mVertexArray.AttachVertexBuffer( mTerrainPointStorage.GetRendererID(), 0, mTerrainPointStorage.GetStride() );
		mVertexArray.AttachIndexBuffer( mTerrainIndicesStorage.GetRendererID() );

		mVertexArray.EnableAttrib( GL_FLOAT, 4, 0, 0, 0 );
	}

	void Terrain::Destroy()
	{
		mTerrainPointGenerator.Destroy();
		mTerrainPointStorage.Destroy();
		mTerrainIndicesStorage.Destroy();

		mNoiseGenerator.Destroy();
		mNoiseStorageTexture.Destroy();

		mVertexArray.Destroy();
		mShader.Destroy();
	}

	void Terrain::Update() {}

	void Terrain::Render( const Renderer& renderer, const LightingProperties& lightingProperties )
	{
		renderer.Render( mVertexArray, mTerrainProperties.mGridW * mTerrainProperties.mGridH * 6, mShader );
	}

	void Terrain::RenderImGui() {}

	void Terrain::RefreshNoise()
	{
		mNoiseStorageTexture.Destroy();
		mNoiseStorageTexture.Create( mTerrainProperties.mGridW + 1, mTerrainProperties.mGridH + 1 );

		mNoiseStorageTexture.BindAsImage( 0 );

		mNoiseGenerator.SetUniform<unsigned int>( "uGridW", mTerrainProperties.mGridW + 1 );
		mNoiseGenerator.SetUniform<unsigned int>( "uGridH", mTerrainProperties.mGridH + 1 );

		mNoiseGenerator.SetUniform<unsigned int>( "uOctaves", mTerrainProperties.mOctaves );
		mNoiseGenerator.SetUniform<float>( "uFrequency", mTerrainProperties.mFrequency );
		mNoiseGenerator.SetUniform<float>( "uLacunarity", mTerrainProperties.mLacunarity );
		mNoiseGenerator.SetUniform<float>( "uGain", mTerrainProperties.mGain );
		mNoiseGenerator.SetUniform<float>( "uXOffset", mTerrainProperties.mXOffset );
		mNoiseGenerator.SetUniform<float>( "uYOffset", mTerrainProperties.mYOffset );
		mNoiseGenerator.SetUniform<float>( "uZoom", mTerrainProperties.mZoom );

		mNoiseGenerator.Dispatch( mTerrainProperties.mGridW + 1, mTerrainProperties.mGridH + 1, 1 );
	}

	void Terrain::RefreshPoints()
	{
		mTerrainPointStorage.Bind( 0 );
		mTerrainIndicesStorage.Bind( 1 );
		mNoiseStorageTexture.BindAsImage( 0 );

		mTerrainPointGenerator.SetUniform<unsigned int>( "uGridX", mTerrainProperties.mGridW );
		mTerrainPointGenerator.SetUniform<unsigned int>( "uGridY", mTerrainProperties.mGridH );

		mTerrainPointGenerator.SetUniform<glm::vec3>( "uTerrainSize", glm::vec3{ 100.0f, mTerrainProperties.mMaxHeight, 100.0f } );

		mTerrainPointGenerator.Dispatch( mTerrainProperties.mGridW, mTerrainProperties.mGridH, 1 );
	}
}
