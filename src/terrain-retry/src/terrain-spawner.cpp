#include "terrain-spawner.hpp"

#include "scene.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>
#include <imgui.h>

namespace TR
{
	void TerrainSpawner::Init()
	{
		PrepareUniformBuffers();

		mTerrains.reserve( 2 );

		for ( int x{ 0 }; x < mTerrains.capacity(); x++ )
		{
			mTerrains.push_back( {} );
			Terrain& terrain = mTerrains[ x ];

			TerrainProperties properties;

			properties.mGridW = 100;
			properties.mGridH = 100;

			properties.mOctaves = 8;
			properties.mFrequency = 1.0f;
			properties.mLacunarity = 2.0f;
			properties.mGain = 0.4f;
			properties.mMaxHeight = 15000.0f;
			properties.mXOffset = 0.0f;
			properties.mYOffset = 0.0f;
			properties.mZoom = 2.0f;

			terrain.Init( properties );
		}
	}

	void TerrainSpawner::Destroy()
	{
		for ( auto terrain : mTerrains )
			terrain.Destroy();
	}

	void TerrainSpawner::Update()
	{
		for ( auto terrain : mTerrains )
			terrain.Update();
	}

	void TerrainSpawner::Render( const Renderer& renderer )
	{
		for ( auto terrain : mTerrains )
			terrain.Render( renderer, mLightingProperties );
	}

	void TerrainSpawner::RenderImGui()
	{
		bool camera{ false };
		if ( ImGui::Begin( "Camera Properties" ) )
		{
			camera = ImGui::DragFloat3( "Position", &mCameraPosition[ 0 ] ) || camera;
			camera = ImGui::DragFloat3( "Rotation", &mCameraRotation[ 0 ] ) || camera;
			camera = ImGui::DragFloat3( "Scale", &mCameraScale[ 0 ] ) || camera;
		}
		ImGui::End();
		if ( camera ) PrepareUniformBuffers();

		bool moved{ false }, changed{ false }, lighting{ false };
		if ( ImGui::Begin( "Texture Properties" ) )
		{
			ImGui::SeparatorText( "Image Properties" );
			changed = ImGui::DragScalar( "Image Width", ImGuiDataType_U32, &mTerrainProperties.mGridW ) || changed;
			changed = ImGui::DragScalar( "Image Height", ImGuiDataType_U32, &mTerrainProperties.mGridH ) || changed;

			ImGui::SeparatorText( "Noise Properties" );
			changed = ImGui::DragScalar( "Octaves", ImGuiDataType_U32, &mTerrainProperties.mOctaves ) || changed;
			changed = ImGui::DragFloat( "Frequency", &mTerrainProperties.mFrequency ) || changed;
			changed = ImGui::DragFloat( "Lacunarity", &mTerrainProperties.mLacunarity ) || changed;
			changed = ImGui::DragFloat( "Gain", &mTerrainProperties.mGain ) || changed;
			changed = ImGui::DragFloat( "Max Height", &mTerrainProperties.mMaxHeight ) || changed;
			changed = ImGui::DragFloat( "Offset X", &mTerrainProperties.mXOffset ) || changed;
			changed = ImGui::DragFloat( "Offset Y", &mTerrainProperties.mYOffset ) || changed;
			changed = ImGui::DragFloat( "Zoom", &mTerrainProperties.mZoom ) || changed;

			ImGui::SeparatorText( "Lighting" );
			ImGui::DragFloat3( "Direction", &mLightingProperties.Direction[ 0 ] );
			ImGui::ColorEdit4( "Color", &mLightingProperties.Color[ 0 ] );
			ImGui::DragFloat( "Intesity", &mLightingProperties.Intensity );
		}
		ImGui::End();

		for ( auto terrain : mTerrains )
		{
			if ( changed )
			{
				terrain.UpdateTerrainProperties( mTerrainProperties );

				terrain.RefreshNoise();
				terrain.RefreshPoints();
			}
		}
	}

	void TerrainSpawner::PrepareUniformBuffers()
	{
		auto frameBufferSize = Scene::GetInstance().GetFrameBufferSize();
		/*
		float aspectRatio = float( frameBufferSize.x ) / frameBufferSize.y;
		glm::mat4 projMtx = glm::perspective( glm::radians( 90.0f ), aspectRatio, 1.0f, 100000.0f );
		*/

		glm::mat4 projMtx = glm::ortho( frameBufferSize.x * -0.5f, frameBufferSize.x * 0.5f, frameBufferSize.y * -0.5f, frameBufferSize.y * 0.5f );

		glm::mat4 viewScaleMtx = glm::scale( glm::mat4{ 1.0f }, mCameraScale );
		glm::mat4 viewRotationMtx = glm::eulerAngleXYZ( mCameraRotation.x, mCameraRotation.y, mCameraRotation.z );
		glm::mat4 viewTranlateMtx = glm::translate( glm::mat4{ 1.0f }, mCameraPosition );
		glm::mat4 viewMtx = viewTranlateMtx * viewRotationMtx * viewScaleMtx;

		glm::mat4 transformationMtx[] = { viewMtx, projMtx };
		mTransformUB.Init( &transformationMtx, sizeof( glm::mat4 ) * 2 );
		mTransformUB.Bind( 0 );

		// Lighting Uniform Buffer
		float* lightingData = ( float* )alloca( sizeof( float ) * 9 );
		std::memcpy( lightingData, glm::value_ptr( mLightingProperties.Color ), sizeof( glm::vec4 ) );
		std::memcpy( lightingData + 4, glm::value_ptr( mLightingProperties.Direction ), sizeof( glm::vec3 ) );
		std::memcpy( lightingData + 8, &mLightingProperties.Intensity, sizeof( float ) );

		mLightingUB.Init( lightingData, sizeof( float ) * 9 );
		mLightingUB.Bind( 1 );
	}
}
