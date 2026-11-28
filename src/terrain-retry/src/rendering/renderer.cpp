#include "rendering/renderer.hpp"

#include "rendering/shader.hpp"
#include "rendering/vertex-array.hpp"

#include <glad/glad.h>

namespace TR
{
	void Renderer::Init() {}
	void Renderer::Destroy() {}

	void Renderer::Render( const VertexArray& va, unsigned int count, const Shader& shader )
	{
		va.Bind();
		shader.Bind();

		glDrawElements( GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr );
	}
}
