#include "rendering/renderer.hpp"

#include "rendering/shader.hpp"
#include "rendering/vertex-array.hpp"

namespace TR
{
	void Renderer::Init() {}
	void Renderer::Destroy() {}

	void Renderer::Render( const VertexArray& va, unsigned int count, const Shader& shader, unsigned int polyMode ) const
	{
		va.Bind();
		shader.Bind();

		glPolygonMode( GL_FRONT_AND_BACK, polyMode );
		glDrawElements( GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr );
	}

	void Renderer::RenderPatches( const VertexArray& va, unsigned int count, const Shader& shader, unsigned int polyMode ) const
	{
		va.Bind();
		shader.Bind();

		glPatchParameteri( GL_PATCH_VERTICES, 4 );

		glPolygonMode( GL_FRONT_AND_BACK, polyMode );
		glDrawArrays( GL_PATCHES, 0, count );
	}
}
