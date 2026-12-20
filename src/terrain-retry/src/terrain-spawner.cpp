#include "terrain-spawner.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>
#include <imgui.h>

namespace TR
{
	void TerrainSpawner::Init()
	{
		UpdateNoiseUniformBuffer();
		UpdateTerrainUniformBuffer();

		mTerrains.reserve( 9 );

		for ( int y{ 0 }; y < 3; y++ )
			for ( int x{ 0 }; x < 3; x++ )
			{
				mTerrains.push_back( {} );
				Terrain& terrain = mTerrains.back();

				NoiseProperties noiseProperties;
				TerrainProperties terrainProperties;

				noiseProperties.mNoiseSize = { 1000, 1000 };

				terrainProperties.PatchCount = { 3, 3 };

				noiseProperties.mOctaves = 8;
				noiseProperties.mFrequency = 1.0f;
				noiseProperties.mLacunarity = 2.0f;
				noiseProperties.mGain = 0.4f;
				noiseProperties.mMaxHeight = 100.0f;
				noiseProperties.mOffset = { x * 2, y * 2 };
				noiseProperties.mZoom = 2.0f;

				terrainProperties.Size = { 10.0f, 10.0f, 10.0f };

				terrain.Init( terrainProperties, noiseProperties );
				terrain.SetPosition( { x * ( terrainProperties.Size.x * terrainProperties.PatchCount.x ), 0.0f, y * ( terrainProperties.Size.y * terrainProperties.PatchCount.y ) } );

				terrain.RefreshNoise( mNoiseUB, mNoiseProperties.mNoiseSize );
				terrain.RefreshPoints( mTerrainUB, mTerrainProperties.PatchCount );
			}
	}

	void TerrainSpawner::Destroy()
	{
		for ( auto& terrain : mTerrains )
			terrain.Destroy();
	}

	void TerrainSpawner::Update()
	{
		for ( auto& terrain : mTerrains )
			terrain.Update();
	}

	void TerrainSpawner::Render( const Renderer& renderer )
	{
		for ( auto& terrain : mTerrains )
			terrain.Render( renderer, mTerrainUB, mTerrainProperties );
	}

	void TerrainSpawner::RenderImGui()
	{
		if ( ImGui::Begin( "Noise Properties" ) )
		{
			bool noiseChanged = false;

			noiseChanged = ImGui::DragScalar( "Image Width", ImGuiDataType_U32, &mNoiseProperties.mNoiseSize.x ) || noiseChanged;
			noiseChanged = ImGui::DragScalar( "Image Height", ImGuiDataType_U32, &mNoiseProperties.mNoiseSize.y ) || noiseChanged;

			ImGui::Separator();

			noiseChanged = ImGui::DragScalar( "Octaves", ImGuiDataType_U32, &mNoiseProperties.mOctaves ) || noiseChanged;
			noiseChanged = ImGui::DragFloat( "Frequency", &mNoiseProperties.mFrequency ) || noiseChanged;
			noiseChanged = ImGui::DragFloat( "Lacunarity", &mNoiseProperties.mLacunarity ) || noiseChanged;
			noiseChanged = ImGui::DragFloat( "Gain", &mNoiseProperties.mGain ) || noiseChanged;
			noiseChanged = ImGui::DragFloat( "Max Height", &mNoiseProperties.mMaxHeight ) || noiseChanged;
			noiseChanged = ImGui::DragFloat2( "Offset", &mNoiseProperties.mOffset[ 0 ] ) || noiseChanged;
			noiseChanged = ImGui::DragFloat( "Zoom", &mNoiseProperties.mZoom ) || noiseChanged;

			if ( noiseChanged ) UpdateNoiseUniformBuffer();
		}
		ImGui::End();

		if ( ImGui::Begin( "Terrain Properties" ) )
		{
			bool terrainChanged = false;

			terrainChanged = ImGui::DragFloat( "Terrain Height", &mTerrainProperties.mTerrainHeightMultiplier ) || terrainChanged;

			terrainChanged = ImGui::DragFloat( "Min Terrain Tessellation Level", &mTerrainProperties.mMinTerrainTessellationLevel ) | terrainChanged;
			terrainChanged = ImGui::DragFloat( "Max Terrain Tessellation Level", &mTerrainProperties.mMaxTerrainTessellationLevel ) | terrainChanged;

			terrainChanged = ImGui::DragFloat( "Min Camera Distance", &mTerrainProperties.mMinCameraDistance ) | terrainChanged;
			terrainChanged = ImGui::DragFloat( "Max Camera Distance", &mTerrainProperties.mMaxCameraDistance ) | terrainChanged;

			if ( terrainChanged ) UpdateTerrainUniformBuffer();
		}
		ImGui::End();

		for ( auto& terrain : mTerrains )
			terrain.RenderImGui();
	}

	void TerrainSpawner::UpdateTerrainUniformBuffer()
	{
		auto terrainBufferSize = sizeof( TerrainProperties );

		std::byte* terrainData = ( std::byte* )alloca( terrainBufferSize );
		std::memset( terrainData, 0, terrainBufferSize );

		std::memcpy( terrainData + 0, &mTerrainProperties.PatchCount[ 0 ], sizeof( glm::uvec2 ) );
		std::memcpy( terrainData + 16, &mTerrainProperties.Size[ 0 ], sizeof( glm::vec3 ) );
		std::memcpy( terrainData + 28, &mTerrainProperties.mTerrainHeightMultiplier, sizeof( float ) );
		std::memcpy( terrainData + 32, &mTerrainProperties.mMinTerrainTessellationLevel, sizeof( float ) );
		std::memcpy( terrainData + 36, &mTerrainProperties.mMaxTerrainTessellationLevel, sizeof( float ) );
		std::memcpy( terrainData + 40, &mTerrainProperties.mMinCameraDistance, sizeof( float ) );
		std::memcpy( terrainData + 44, &mTerrainProperties.mMaxCameraDistance, sizeof( float ) );

		mTerrainUB.PutData( terrainData, sizeof( terrainBufferSize ) );
	}

	void TerrainSpawner::UpdateNoiseUniformBuffer()
	{
		auto noiseBufferSize = sizeof( NoiseProperties );

		std::byte* noiseData = ( std::byte* )alloca( noiseBufferSize );
		std::memset( noiseData, 0, noiseBufferSize );

		std::memcpy( noiseData + 0, &mNoiseProperties.mNoiseSize[ 0 ], sizeof( glm::uvec2 ) );
		std::memcpy( noiseData + 8, &mNoiseProperties.mOctaves, sizeof( float ) );
		std::memcpy( noiseData + 12, &mNoiseProperties.mFrequency, sizeof( float ) );
		std::memcpy( noiseData + 16, &mNoiseProperties.mLacunarity, sizeof( float ) );
		std::memcpy( noiseData + 20, &mNoiseProperties.mGain, sizeof( float ) );
		std::memcpy( noiseData + 24, &mNoiseProperties.mMaxHeight, sizeof( float ) );
		std::memcpy( noiseData + 28, &mNoiseProperties.mZoom, sizeof( float ) );
		std::memcpy( noiseData + 32, &mNoiseProperties.mOffset[ 0 ], sizeof( glm::vec2 ) );

		mNoiseUB.PutData( noiseData, noiseBufferSize );
		mNoiseUB.Bind( 0 );

		for ( auto& terrain : mTerrains )
			terrain.RefreshNoise( mNoiseUB, mNoiseProperties.mNoiseSize );
	}
}
