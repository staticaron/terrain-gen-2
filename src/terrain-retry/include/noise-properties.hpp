#pragma once

#include <glm/glm.hpp>

namespace TR
{
	struct NoiseProperties
	{
		glm::uvec2 mNoiseSize{ 100, 100 }; // offset: 0, alignment: 8, padding: 0

		unsigned int mOctaves{ 8 }; // offset:  8, alignment: 4, padding: 0
		float mFrequency{ 1.0f };   // offset: 12, alignment: 4, padding: 0
		float mLacunarity{ 2.0f };  // offset: 16, alignment: 4, padding: 0
		float mGain{ 0.4f };	    // offset: 20, alignment: 4, padding: 0
		float mMaxHeight{ 100.0f }; // offset: 24, alignment: 4, padding: 0
		float mZoom{ 2.0f };	    // offset: 28, alignment: 4, padding: 0

		glm::vec2 mOffset{ 0.0f, 0.0f }; // offset: 32, alignment: 8, padding: 0
	};
}
