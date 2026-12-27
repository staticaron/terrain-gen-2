#include "terrain.hpp"

#include "logger.hpp"
#include "noise-properties.hpp"
#include "primitives/vertex.hpp"
#include "rendering/renderer.hpp"
#include "rendering/uniform-buffer.hpp"
#include "terrain-properties.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>

#include <glad/glad.h>
#include <imgui.h>

namespace TR
{
	static unsigned int TerrainCounter = 0;

	void Terrain::Init( const TerrainProperties& terrainProperties, const NoiseProperties& noiseProperties, const glm::ivec2& indexInGrid )
	{
		mIndexInGrid = indexInGrid;

		// Generate an empty noise texture and load the nosie generating shader
		//
		//
		mNoiseGenerator.Init( RESOURCE_DIR "shaders/noise-gen.compute.glsl" );
		mNoiseStorageTexture.Create( noiseProperties.mNoiseSize.x + 2, noiseProperties.mNoiseSize.y + 2, nullptr, GL_NEAREST );

		// Generate the terrain points based on the noise texture
		//
		//
		mTerrainPointGenerator.Init( RESOURCE_DIR "shaders/terrain-patch.compute.glsl" );
		mTerrainPointStorage.Init( nullptr, terrainProperties.PatchCount.x * terrainProperties.PatchCount.y * 4, sizeof( PatchVertex ) );

		// Prepare the Vertex Arrays for Rendering
		//
		//
		mVertexArray.Init();

		ShaderLocations shaderLocations;
		shaderLocations.VertexShader = RESOURCE_DIR "shaders/terrain/terrain.vert.glsl";
		shaderLocations.FragmentShader = RESOURCE_DIR "shaders/terrain/terrain.frag.glsl";
		shaderLocations.TesellationControlShader = RESOURCE_DIR "shaders/terrain/terrain.tesc.glsl";
		shaderLocations.TesellationEvalutionShader = RESOURCE_DIR "shaders/terrain/terrain.tese.glsl";
		mShader.Init( shaderLocations );
		mShader.SetUniform<glm::mat4>( "uModel", glm::mat4{ 1.0f } );

		mVertexArray.AttachVertexBuffer( mTerrainPointStorage.GetRendererID(), 0, mTerrainPointStorage.GetStride() );

		mVertexArray.EnableAttrib( GL_FLOAT, 4, 0, 0, 0 );
		mVertexArray.EnableAttrib( GL_FLOAT, 4, 1, 0, offsetof( PatchVertex, UV ) );

		ShaderLocations wiremeshShaderLocations;
		wiremeshShaderLocations.VertexShader = RESOURCE_DIR "shaders/terrain/terrain.vert.glsl";
		wiremeshShaderLocations.FragmentShader = RESOURCE_DIR "shaders/terrain/wiremesh.frag.glsl";
		wiremeshShaderLocations.TesellationControlShader = RESOURCE_DIR "shaders/terrain/terrain.tesc.glsl";
		wiremeshShaderLocations.TesellationEvalutionShader = RESOURCE_DIR "shaders/terrain/terrain.tese.glsl";
		mWiremeshShader.Init( wiremeshShaderLocations );
		mWiremeshShader.SetUniform<glm::mat4>( "uModel", glm::mat4{ 1.0f } );
	}

	void Terrain::Destroy()
	{
		mTerrainPointGenerator.Destroy();
		mTerrainPointStorage.Destroy();

		mNoiseGenerator.Destroy();
		mNoiseStorageTexture.Destroy();

		mVertexArray.Destroy();
		mShader.Destroy();
		mWiremeshShader.Destroy();
	}

	void Terrain::Update() {}

	void Terrain::Render( const Renderer& renderer, const UniformBuffer& terrainUB, TerrainProperties terrainProperties )
	{
		terrainUB.Bind( 2 );

		glm::mat4 translationMtx = glm::translate( glm::mat4{ 1.0f }, mTerrainPosition );
		glm::mat4 rotationMtx = glm::eulerAngleXYZ( mTerrainRotation.x, mTerrainRotation.y, mTerrainRotation.z );
		glm::mat4 scaleMtx = glm::scale( glm::mat4{ 1.0f }, mTerrainScale );
		glm::mat4 modelMtx = translationMtx * rotationMtx * scaleMtx;
		mShader.SetUniform( "uModelMtx", modelMtx );
		mWiremeshShader.SetUniform( "uModelMtx", modelMtx );

		mNoiseStorageTexture.BindAsSampler( 0 );
		mShader.SetUniform<unsigned int>( "uNoiseTex", 0 );
		mWiremeshShader.SetUniform<unsigned int>( "uNoiseTex", 0 );

		renderer.RenderPatches( mVertexArray, terrainProperties.PatchCount.x * terrainProperties.PatchCount.y * 4, mShader, GL_FILL );

		glEnable( GL_POLYGON_OFFSET_LINE );
		glPolygonOffset( -1.0f, -1.0f );
		glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );

		renderer.RenderPatches( mVertexArray, terrainProperties.PatchCount.x * terrainProperties.PatchCount.y * 4, mWiremeshShader, GL_LINE );
	}

	void Terrain::RenderImGui() {}

	void Terrain::RefreshNoise( const UniformBuffer& noiseUB, const NoiseProperties& noiseProperties, const glm::vec2& noiseOffset )
	{
		mNoiseStorageTexture.Destroy();
		mNoiseStorageTexture.Create( noiseProperties.mNoiseSize.x + 2, noiseProperties.mNoiseSize.y + 2, nullptr, GL_NEAREST );
		mNoiseStorageTexture.BindAsImage( 0 );

		glm::vec2 noiseOffsetNew = { ( noiseProperties.mNoiseSize.x + 2 ) * 2 - 2, ( noiseProperties.mNoiseSize.y + 2 ) * 2 - 2 };
		noiseOffsetNew.x *= mIndexInGrid.x;
		noiseOffsetNew.y *= mIndexInGrid.y;

		noiseUB.Bind( 0 );
		mNoiseGenerator.SetUniform<glm::vec2>( "uOffsetXY", noiseOffsetNew );
		mNoiseGenerator.Dispatch( noiseProperties.mNoiseSize.x + 2, noiseProperties.mNoiseSize.y + 2, 1 );
	}

	void Terrain::RefreshPoints( const UniformBuffer& terrainUB, glm::uvec2 patchCount )
	{
		mTerrainPointStorage.Bind( 0 );
		terrainUB.Bind( 0 );

		mTerrainPointGenerator.Dispatch( patchCount.x, patchCount.y, 1 );
	}
}
