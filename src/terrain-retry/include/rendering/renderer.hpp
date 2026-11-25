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

		void Render( const VertexArray& va, const IndexBuffer& ib, const Shader& shader );

	private:
	private:
	};
}
