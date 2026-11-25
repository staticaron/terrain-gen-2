#pragma once

namespace TR
{
	class VertexBuffer;
	class IndexBuffer;
}

namespace TR
{
	class VertexArray
	{
	public:
		void Init();
		void Destroy();

		void Bind() const;
		void UnBind() const;

		void AttachVertexBuffer( const VertexBuffer& vertexBuffer, unsigned int bindingIndex, unsigned int stride );
		void AttachIndexBuffer( const IndexBuffer& indexBuffer );

	private:
	private:
		unsigned int mRendererID{ 0 };
	};
}
