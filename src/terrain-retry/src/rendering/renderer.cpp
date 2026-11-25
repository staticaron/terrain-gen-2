#include "rendering/renderer.hpp"

#include "rendering/index-buffer.hpp"
#include "rendering/shader.hpp"
#include "rendering/vertex-array.hpp"

#include <glad/glad.h>

namespace TR
{
	void Renderer::Init() {}
	void Renderer::Destroy() {}

	void Renderer::Render( const VertexArray& va, const IndexBuffer& ib, const Shader& shader )
	{
		va.Bind();
		ib.Bind();
		shader.Bind();

		glDrawElements( GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_BYTE, nullptr );
	}
}
