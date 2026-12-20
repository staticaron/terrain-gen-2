#include "rendering/renderer.hpp"

#include "rendering/shader.hpp"
#include "rendering/vertex-array.hpp"

#include <glad/glad.h>

#define LINE 0

namespace TR
{
	void Renderer::Init() {}
	void Renderer::Destroy() {}

	void Renderer::Render( const VertexArray& va, unsigned int count, const Shader& shader ) const
	{
		va.Bind();
		shader.Bind();

#if LINE
		glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
		glDrawElements( GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr );
#else
		glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
		glDrawElements( GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr );
#endif
	}

	void Renderer::RenderPatches( const VertexArray& va, unsigned int count, const Shader& shader ) const
	{
		va.Bind();
		shader.Bind();

		glPatchParameteri( GL_PATCH_VERTICES, 4 );

#if LINE
		glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
		glDrawArrays( GL_PATCHES, 0, count );
#else
		glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
		glDrawArrays( GL_PATCHES, 0, count );
#endif
	}
}
