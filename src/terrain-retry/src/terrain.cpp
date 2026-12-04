#include "terrain.hpp"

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
	void Terrain::Init()
	{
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

		// Create the Transformation Matrices as Uniform Buffer
		//
		//
		glm::mat4 projMtx = glm::perspective( glm::radians( 90.0f ), 16 / 9.0f, 1.0f, 100000.0f );
		glm::mat4 viewMtx = glm::mat4( 1.0f );

		glm::mat4 modelRotationMtx = glm::eulerAngleXYZ( mTerrainRotation.x, mTerrainRotation.y, mTerrainRotation.z );
		glm::mat4 modelMtx = glm::translate( modelRotationMtx, mTerrainPosition );

		glm::mat4 transformationMtx[] = { viewMtx, projMtx };
		mTransformationMtxUniformBuffer.Init( nullptr, sizeof( glm::mat4 ) * 2 );
		mTransformationMtxUniformBuffer.PutData( &transformationMtx, sizeof( glm::mat4 ) * 2 );
		mTransformationMtxUniformBuffer.Bind( 0 );

		mVertexArray.Init();

		mShader.Init( RESOURCE_DIR "shaders/terrain.vert.glsl", RESOURCE_DIR "shaders/terrain.frag.glsl" );
		mShader.SetUniform<glm::mat4>( "uModel", glm::mat4{ 1.0f } );

		mVertexArray.AttachVertexBuffer( mTerrainPointStorage.GetRendererID(), 0, mTerrainPointStorage.GetStride() );
		mVertexArray.AttachIndexBuffer( mTerrainIndicesStorage.GetRendererID() );

		mVertexArray.EnableAttrib( GL_FLOAT, 4, 0, 0, 0 );

		mRenderer.Init();
	}

	void Terrain::Destroy() {}

	void Terrain::Update() {}
	void Terrain::Render()
	{
		mRenderer.Render( mVertexArray, mTerrainProperties.mGridW * mTerrainProperties.mGridH * 6, mShader );
	}

	void Terrain::RenderImGui()
	{
		bool changed = false;
		bool moved = false;
		if ( ImGui::Begin( "Texture Properties" ) )
		{
			ImGui::SeparatorText( "Transform" );
			moved = ImGui::DragFloat3( "Position", glm::value_ptr( mTerrainPosition ) ) || moved;
			moved = ImGui::DragFloat3( "Rotation", glm::value_ptr( mTerrainRotation ) ) || moved;

			ImGui::SeparatorText( "Noise Properties" );
			changed = ImGui::DragScalar( "Image Width", ImGuiDataType_U32, &mTerrainProperties.mGridW ) || changed;
			changed = ImGui::DragScalar( "Image Height", ImGuiDataType_U32, &mTerrainProperties.mGridH ) || changed;

			changed = ImGui::DragScalar( "Octaves", ImGuiDataType_U32, &mTerrainProperties.mOctaves ) || changed;
			changed = ImGui::DragFloat( "Frequency", &mTerrainProperties.mFrequency ) || changed;
			changed = ImGui::DragFloat( "Lacunarity", &mTerrainProperties.mLacunarity ) || changed;
			changed = ImGui::DragFloat( "Gain", &mTerrainProperties.mGain ) || changed;
			changed = ImGui::DragFloat( "Displace", &mTerrainProperties.mDisplacementAmount ) || changed;

			changed = ImGui::DragFloat( "Max Height", &mTerrainProperties.mMaxHeight ) || changed;

			changed = ImGui::DragFloat( "Offset X", &mTerrainProperties.mXOffset ) || changed;
			changed = ImGui::DragFloat( "Offset Y", &mTerrainProperties.mYOffset ) || changed;

			changed = ImGui::DragFloat( "Zoom", &mTerrainProperties.mZoom ) || changed;
		}
		ImGui::End();

		if ( changed )
		{
			RefreshNoise();
			RefreshPoints();
		}

		if ( moved )
		{
			glm::mat4 modelRotationMtx = glm::eulerAngleXYZ( mTerrainRotation.x, mTerrainRotation.y, mTerrainRotation.z );
			glm::mat4 modelMtx = glm::translate( modelRotationMtx, mTerrainPosition );

			mShader.SetUniform( "uModel", modelMtx );
		}

		if ( ImGui::Begin( "Noise Preview" ) ) ImGui::Image( mNoiseStorageTexture.GetRendererID(), ImVec2{ 400, 400 } );
		ImGui::End();
	}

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
		mNoiseGenerator.SetUniform<float>( "uDisplacementAmount", mTerrainProperties.mDisplacementAmount );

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
