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
	static unsigned int TerrainCounter = 0;

	void Terrain::Init( const TerrainProperties& properties )
	{
		mTerrainProperties = properties;

		// Generate the Noise Texture
		//
		//
		mNoiseGenerator.Init( RESOURCE_DIR "shaders/noise-gen.compute.glsl" );
		mNoiseStorageTexture.Create( mTerrainProperties.mNoiseWidth + 1, mTerrainProperties.mNoiseHeight + 1, nullptr );

		RefreshNoise();

		// Generate the terrain points based on the noise texture
		//
		//
		mTerrainPointGenerator.Init( RESOURCE_DIR "shaders/terrain-patch.compute.glsl" );
		mTerrainPointStorage.Init( nullptr, mTerrainProperties.mPatchCountX * mTerrainProperties.mPatchCountY * 4, sizeof( PatchVertex ) );

		RefreshPoints();

		// Prepare the Vertex Arrays for Rendering
		//
		//
		mVertexArray.Init();

		ShaderLocations shaderLocations;
		shaderLocations.VertexShader = RESOURCE_DIR "shaders/test-shaders/test.vert.glsl";
		shaderLocations.FragmentShader = RESOURCE_DIR "shaders/test-shaders/test.frag.glsl";
		shaderLocations.TesellationControlShader = RESOURCE_DIR "shaders/test-shaders/test.tcs.glsl";
		shaderLocations.TesellationEvalutionShader = RESOURCE_DIR "shaders/test-shaders/test.tes.glsl";
		mShader.Init( shaderLocations );
		mShader.SetUniform<glm::mat4>( "uModel", glm::mat4{ 1.0f } );

		mVertexArray.AttachVertexBuffer( mTerrainPointStorage.GetRendererID(), 0, mTerrainPointStorage.GetStride() );

		mVertexArray.EnableAttrib( GL_FLOAT, 4, 0, 0, 0 );
		mVertexArray.EnableAttrib( GL_FLOAT, 4, 1, 0, offsetof( PatchVertex, UV ) );
	}

	void Terrain::Destroy()
	{
		mTerrainPointGenerator.Destroy();
		mTerrainPointStorage.Destroy();

		mNoiseGenerator.Destroy();
		mNoiseStorageTexture.Destroy();

		mVertexArray.Destroy();
		mShader.Destroy();
	}

	void Terrain::Update() {}

	void Terrain::Render( const Renderer& renderer, const LightingProperties& lightingProperties )
	{
		glm::mat4 translationMtx = glm::translate( glm::mat4{ 1.0f }, mTerrainPosition );
		glm::mat4 rotationMtx = glm::eulerAngleXYZ( mTerrainRotation.x, mTerrainRotation.y, mTerrainRotation.z );
		glm::mat4 scaleMtx = glm::scale( glm::mat4{ 1.0f }, mTerrainScale );
		glm::mat4 modelMtx = translationMtx * rotationMtx * scaleMtx;
		mShader.SetUniform( "uModelMtx", modelMtx );

		mNoiseStorageTexture.BindAsSampler( 0 );
		mShader.SetUniform<unsigned int>( "uNoiseMap", 0 );

		renderer.RenderPatches( mVertexArray, mTerrainProperties.mPatchCountX * mTerrainProperties.mPatchCountY * 4, mShader );
	}

	void Terrain::RenderImGui()
	{
		unsigned int terrainIdentifier = TerrainCounter++ % 9;

		ImGui::PushID( std::to_string( terrainIdentifier ).c_str() );
		std::string terrainName = "Terrain - " + std::to_string( terrainIdentifier );

		ImGui::Begin( terrainName.c_str() );

		ImGui::SeparatorText( "Transform - " );
		ImGui::DragFloat3( "Position", &mTerrainPosition[ 0 ] );
		ImGui::DragFloat3( "Rotation", &mTerrainRotation[ 0 ] );
		ImGui::DragFloat3( "Scale", &mTerrainScale[ 0 ] );

		bool moved{ false }, changed{ false }, lighting{ false };
		ImGui::SeparatorText( "Texture Properties" );
		changed = ImGui::DragScalar( "Image Width", ImGuiDataType_U32, &mTerrainProperties.mNoiseWidth ) || changed;
		changed = ImGui::DragScalar( "Image Height", ImGuiDataType_U32, &mTerrainProperties.mNoiseHeight ) || changed;

		ImGui::SeparatorText( "Noise Properties" );
		changed = ImGui::DragScalar( "Octaves", ImGuiDataType_U32, &mTerrainProperties.mOctaves ) || changed;
		changed = ImGui::DragFloat( "Frequency", &mTerrainProperties.mFrequency ) || changed;
		changed = ImGui::DragFloat( "Lacunarity", &mTerrainProperties.mLacunarity ) || changed;
		changed = ImGui::DragFloat( "Gain", &mTerrainProperties.mGain ) || changed;
		changed = ImGui::DragFloat( "Max Height", &mTerrainProperties.mMaxHeight ) || changed;
		changed = ImGui::DragFloat( "Offset X", &mTerrainProperties.mXOffset ) || changed;
		changed = ImGui::DragFloat( "Offset Y", &mTerrainProperties.mYOffset ) || changed;
		changed = ImGui::DragFloat( "Zoom", &mTerrainProperties.mZoom ) || changed;

		if ( changed )
		{
			UpdateTerrainProperties( mTerrainProperties );
			RefreshNoise();
			RefreshPoints();
		}

		ImGui::End();

		ImGui::PopID();
	}

	void Terrain::RefreshNoise()
	{
		mNoiseStorageTexture.Destroy();
		mNoiseStorageTexture.Create( mTerrainProperties.mNoiseWidth + 1, mTerrainProperties.mNoiseHeight + 1 );

		mNoiseStorageTexture.BindAsImage( 0 );

		mNoiseGenerator.SetUniform<unsigned int>( "uGridW", mTerrainProperties.mNoiseWidth + 1 );
		mNoiseGenerator.SetUniform<unsigned int>( "uGridH", mTerrainProperties.mNoiseHeight + 1 );

		mNoiseGenerator.SetUniform<unsigned int>( "uOctaves", mTerrainProperties.mOctaves );

		mNoiseGenerator.SetUniform<float>( "uFrequency", mTerrainProperties.mFrequency );
		mNoiseGenerator.SetUniform<float>( "uLacunarity", mTerrainProperties.mLacunarity );
		mNoiseGenerator.SetUniform<float>( "uGain", mTerrainProperties.mGain );
		mNoiseGenerator.SetUniform<float>( "uXOffset", mTerrainProperties.mXOffset );
		mNoiseGenerator.SetUniform<float>( "uYOffset", mTerrainProperties.mYOffset );
		mNoiseGenerator.SetUniform<float>( "uZoom", mTerrainProperties.mZoom );

		mNoiseGenerator.Dispatch( mTerrainProperties.mNoiseWidth + 1, mTerrainProperties.mNoiseHeight + 1, 1 );
	}

	void Terrain::RefreshPoints()
	{
		mTerrainPointStorage.Bind( 0 );

		mTerrainPointGenerator.SetUniform<unsigned int>( "uGridX", mTerrainProperties.mPatchCountX );
		mTerrainPointGenerator.SetUniform<unsigned int>( "uGridY", mTerrainProperties.mPatchCountY );

		mTerrainPointGenerator.SetUniform<glm::vec3>( "uTerrainSize", mTerrainProperties.mTerrainSize );

		mTerrainPointGenerator.Dispatch( mTerrainProperties.mPatchCountX, mTerrainProperties.mPatchCountY, 1 );
	}
}
