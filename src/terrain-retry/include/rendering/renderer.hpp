#pragma once

#include <glad/glad.h>

namespace TR
{
	class VertexArray;
	class IndexBuffer;
	class Shader;
}

namespace TR
{
	class Renderer
	{
	public:
		void Init();
		void Destroy();

		void Render( const VertexArray& va, unsigned int count, const Shader& shader, unsigned int polyMode = GL_FILL ) const;
		void RenderPatches( const VertexArray& va, unsigned int count, const Shader& shader, unsigned int polyMode = GL_FILL ) const;

	private:
	private:
	};
}
