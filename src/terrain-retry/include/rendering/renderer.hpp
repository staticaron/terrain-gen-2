#pragma once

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

		void Render( const VertexArray& va, unsigned int count, const Shader& shader ) const;
		void RenderPatches( const VertexArray& va, unsigned int count, const Shader& shader ) const;

	private:
	private:
	};
}
