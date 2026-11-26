#include "terrain.hpp"

#include "primitives/vertex.hpp"

#include <glad/glad.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/glm.hpp>
#include <imgui.h>

namespace TR
{
	void Terrain::Init()
	{
		// Generate the Noise
		//
		//
		mNoiseGenerator.Init( RESOURCE_DIR "shaders/noise-gen.compute.glsl" );
		mNoiseStorageTexture.Create( 10, 10, nullptr );

		RefreshNoise();

		// Generate the terrain points
		//
		//
		mTerrainPointGenerator.Init( RESOURCE_DIR "shaders/terrain-point.compute.glsl" );

		// Prepare the storage for terrain points
		mTerrainPointStorage.Init( nullptr, sizeof( float ) * 4 * 100 );

		// Dispatch the point generation shader and store the update points
		mTerrainPointStorage.Bind( 0 );
		mNoiseStorageTexture.BindAsImage( 0 );

		mTerrainPointGenerator.SetUniform<unsigned int>( "uGridX", 10 );
		mTerrainPointGenerator.SetUniform<unsigned int>( "uGridY", 10 );

		mTerrainPointGenerator.Dispatch( 10, 10, 1 );

		// Create the Transformation Matrices
		//
		//
		glm::mat4 projMtx = glm::perspective( glm::radians( 90.0f ), 16 / 9.0f, 1.0f, 1000.0f );
		glm::mat4 viewMtx = glm::mat4( 1.0f );

		glm::mat4 transformationMtx[] = { viewMtx, projMtx };

		mTransformationMtxUniformBuffer.Init( nullptr, sizeof( glm::mat4 ) * 2 );
		mTransformationMtxUniformBuffer.PutData( &transformationMtx, sizeof( glm::mat4 ) * 2 );

		mTransformationMtxUniformBuffer.Bind( 0 );

		// clang-format off
		std::array<Vertex, 4> vertices = 
		{
			Vertex{ {-0.5f, -0.5f, -10.0f, 1.0f},{ 1.0f, 1.0f, 1.0f, 1.0f }},
			Vertex{ { 0.5f, -0.5f, -10.0f, 1.0f},{ 1.0f, 1.0f, 1.0f, 1.0f }},
			Vertex{ { 0.5f,  0.5f, -10.0f, 1.0f},{ 1.0f, 1.0f, 1.0f, 1.0f }},
			Vertex{ {-0.5f,  0.5f, -10.0f, 1.0f},{ 1.0f, 1.0f, 1.0f, 1.0f }},
		};

		unsigned int indices[] = 
		{
			0, 1, 2,
			2, 3, 0,
		};
		// clang-format on

		mVertexArray.Init();

		mVertexBuffer.Init( vertices.data(), sizeof( Vertex ) * vertices.size() );
		mIndexBuffer.Init( indices, 6 );

		mShader.Init( RESOURCE_DIR "shaders/terrain.vert.glsl", RESOURCE_DIR "shaders/terrain.frag.glsl" );
		mShader.SetUniform<glm::mat4>( "uModel", glm::mat4{ 1.0f } );

		mVertexArray.AttachVertexBuffer( mVertexBuffer, 0, sizeof( Vertex ) );
		mVertexArray.AttachIndexBuffer( mIndexBuffer );

		mVertexArray.EnableAttrib( GL_FLOAT, 4, 0, 0, 0 );
		mVertexArray.EnableAttrib( GL_FLOAT, 4, 1, 0, offsetof( Vertex, Color ) );

		mRenderer.Init();
	}

	void Terrain::Destroy() {}

	void Terrain::Update() {}
	void Terrain::Render()
	{
		mRenderer.Render( mVertexArray, mIndexBuffer, mShader );
	}

	void Terrain::RenderImGui()
	{
		bool changed = false;
		if ( ImGui::Begin( "Texture Properties" ) )
		{
			changed = ImGui::DragScalar( "Image Width", ImGuiDataType_U32, &mTerrainProperties.mGridW ) || changed;
			changed = ImGui::DragScalar( "Image Height", ImGuiDataType_U32, &mTerrainProperties.mGridH ) || changed;
			ImGui::Spacing();

			changed = ImGui::DragScalar( "Octaves", ImGuiDataType_U32, &mTerrainProperties.mOctaves ) || changed;
			changed = ImGui::DragFloat( "Frequency", &mTerrainProperties.mFrequency ) || changed;
			changed = ImGui::DragFloat( "Lacunarity", &mTerrainProperties.mLacunarity ) || changed;
			changed = ImGui::DragFloat( "Max Height", &mTerrainProperties.mMaxHeight ) || changed;

			changed = ImGui::DragFloat( "Offset X", &mTerrainProperties.mXOffset ) || changed;
			changed = ImGui::DragFloat( "Offset Y", &mTerrainProperties.mYOffset ) || changed;

			changed = ImGui::DragFloat( "Zoom", &mTerrainProperties.mZoom ) || changed;
		}
		ImGui::End();

		if ( changed ) RefreshNoise();

		if ( ImGui::Begin( "Noise Preview" ) ) ImGui::Image( mNoiseStorageTexture.GetRendererID(), ImVec2{ 400, 400 } );
		ImGui::End();
	}

	void Terrain::RefreshNoise()
	{
		mNoiseStorageTexture.Destroy();
		mNoiseStorageTexture.Create( mTerrainProperties.mGridW, mTerrainProperties.mGridH );

		mNoiseStorageTexture.BindAsImage( 0 );

		mNoiseGenerator.SetUniform<unsigned int>( "uGridW", mTerrainProperties.mGridW );
		mNoiseGenerator.SetUniform<unsigned int>( "uGridH", mTerrainProperties.mGridH );

		mNoiseGenerator.SetUniform<unsigned int>( "uOctaves", mTerrainProperties.mOctaves );
		mNoiseGenerator.SetUniform<float>( "uFrequency", mTerrainProperties.mFrequency );
		mNoiseGenerator.SetUniform<float>( "uLacunarity", mTerrainProperties.mLacunarity );
		mNoiseGenerator.SetUniform<float>( "uGain", mTerrainProperties.mGain );

		mNoiseGenerator.SetUniform<float>( "uXOffset", mTerrainProperties.mXOffset );
		mNoiseGenerator.SetUniform<float>( "uYOffset", mTerrainProperties.mYOffset );

		mNoiseGenerator.SetUniform<float>( "uZoom", mTerrainProperties.mZoom );

		mNoiseGenerator.Dispatch( mTerrainProperties.mGridW, mTerrainProperties.mGridH, 1 );
	}
}
