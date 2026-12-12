#pragma once

#include <glm/glm.hpp>

namespace TR
{
	struct Vertex
	{
		glm::vec4 Position;
		glm::vec4 Color;
	};

	struct PatchVertex
	{
		glm::vec4 Position;
		glm::vec4 UV;
	};
}
