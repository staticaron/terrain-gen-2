#pragma once

#include <glm/glm.hpp>

namespace TR
{
	struct LightingProperties
	{
		glm::vec4 Color{ 1.0f };
		glm::vec3 Direction{ 1.0f };
		float Intensity{ 1.0f };
	};
}
