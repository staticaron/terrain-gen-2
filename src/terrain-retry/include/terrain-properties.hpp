#pragma once

#include <glm/glm.hpp>

namespace TR
{
	struct TerrainProperties
	{
		glm::uvec2 PatchCount{ 3, 3 };			     // offset: 0, alignment: 8, padding: 8
		alignas( 16 ) glm::vec3 Size{ 10.0f, 10.0f, 10.0f }; // offset: 16, alignment: 16, padding: 0

		float mTerrainHeightMultiplier{ 50.0f }; // offset: 28, alignment: 4, padding: 0

		float mMinTerrainTessellationLevel{ 1.0f };  // offset: 32, alignment: 4, padding: 0
		float mMaxTerrainTessellationLevel{ 20.0f }; // offset: 36, alignment: 4, padding: 0

		float mMinCameraDistance{ 10.0f };  // offset: 40, alignment: 4, padding: 0
		float mMaxCameraDistance{ 100.0f }; // offset: 44, alignment: 4, padding: 0

		// Total Size is 48 bytes
	};
}
