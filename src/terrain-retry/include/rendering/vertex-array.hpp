#pragma once

namespace TR
{
	class VertexBuffer;
	class ShaderStorageBuffer;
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

		void EnableAttrib( unsigned int type, unsigned int count, unsigned int attributeIndex, unsigned int bindingIndex, unsigned int offset );

		unsigned int GetRendererID() const { return mRendererID; }

		void AttachVertexBuffer( const VertexBuffer& vertexBuffer, unsigned int bindingIndex, unsigned int stride );
		void AttachVertexBuffer( const unsigned int& shaderStorageBufferID, unsigned int bindingIndex, unsigned int stride );
		void AttachIndexBuffer( const IndexBuffer& indexBuffer );
		void AttachIndexBuffer( const unsigned int& bufferRendererID );

	private:
	private:
		unsigned int mRendererID{ 0 };
	};
}
