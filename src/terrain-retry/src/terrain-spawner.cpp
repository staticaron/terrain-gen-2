#include "terrain-spawner.hpp"

#include "logger.hpp"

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
			properties.mMaxHeight = 100.0f;
			properties.mXOffset = x * 2;
			properties.mYOffset = 0.0f;
			properties.mZoom = 2.0f;

			properties.mTerrainSize = { 1.0f, 1.0f, 1.0f };

			terrain.Init( properties );
			terrain.SetPosition( { x * properties.mTerrainSize.x * properties.mGridW, 0.0f, 0.0f } );

			INFO( "Terrain Rendering at {}, {}, {}", x * properties.mTerrainSize.x * properties.mGridW, 0.0f, 0.0f );
		}
	}

	void TerrainSpawner::Destroy()
	{
		for ( auto& terrain : mTerrains )
			terrain.Destroy();
	}

	void TerrainSpawner::Update()
	{
		PrepareUniformBuffers();

		for ( auto& terrain : mTerrains )
			terrain.Update();
	}

	void TerrainSpawner::Render( const Renderer& renderer )
	{
		for ( auto& terrain : mTerrains )
			terrain.Render( renderer, mLightingProperties );
	}

	void TerrainSpawner::RenderImGui()
	{
		ImGui::SeparatorText( "Lighting" );
		ImGui::DragFloat3( "Direction", &mLightingProperties.Direction[ 0 ] );
		ImGui::ColorEdit4( "Color", &mLightingProperties.Color[ 0 ] );
		ImGui::DragFloat( "Intesity", &mLightingProperties.Intensity );

		for ( auto& terrain : mTerrains )
			terrain.RenderImGui();
	}

	void TerrainSpawner::PrepareUniformBuffers()
	{
		// Lighting Uniform Buffer
		float* lightingData = ( float* )alloca( sizeof( float ) * 9 );
		std::memcpy( lightingData, glm::value_ptr( mLightingProperties.Color ), sizeof( glm::vec4 ) );
		std::memcpy( lightingData + 4, glm::value_ptr( mLightingProperties.Direction ), sizeof( glm::vec3 ) );
		std::memcpy( lightingData + 8, &mLightingProperties.Intensity, sizeof( float ) );

		mLightingUB.Init( lightingData, sizeof( float ) * 9 );
		mLightingUB.Bind( 1 );
	}
}
