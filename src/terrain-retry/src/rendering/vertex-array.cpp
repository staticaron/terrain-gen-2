#include "rendering/vertex-array.hpp"

#include "rendering/index-buffer.hpp"
#include "rendering/shader-storage-buffer.hpp"
#include "rendering/vertex-buffer.hpp"

#include <glad/glad.h>

namespace TR
{
	void VertexArray::Init()
	{
		glCreateVertexArrays( 1, &mRendererID );
	}

	void VertexArray::Destroy()
	{
		glDeleteVertexArrays( 1, &mRendererID );
	}

	void VertexArray::Bind() const
	{
		glBindVertexArray( mRendererID );
	}
	void VertexArray::UnBind() const
	{
		glBindVertexArray( 0 );
	}

	void VertexArray::EnableAttrib( unsigned int type, unsigned int count, unsigned int attributeIndex, unsigned int bindingIndex, unsigned int offset )
	{
		glEnableVertexArrayAttrib( mRendererID, attributeIndex );
		glVertexArrayAttribFormat( mRendererID, attributeIndex, count, type, GL_FALSE, offset );
		glVertexArrayAttribBinding( mRendererID, attributeIndex, bindingIndex );
	}

	void VertexArray::AttachVertexBuffer( const VertexBuffer& vertexBuffer, unsigned int bindingIndex, unsigned int stride )
	{
		glVertexArrayVertexBuffer( mRendererID, bindingIndex, vertexBuffer.GetRendererID(), 0, stride );
	}

	void VertexArray::AttachVertexBuffer( const unsigned int& shaderStorageBufferID, unsigned int bindingIndex, unsigned int stride )
	{
		glVertexArrayVertexBuffer( mRendererID, bindingIndex, shaderStorageBufferID, 0, stride );
	}

	void VertexArray::AttachIndexBuffer( const IndexBuffer& indexBuffer )
	{
		glVertexArrayElementBuffer( mRendererID, indexBuffer.GetRendererID() );
	}

	void VertexArray::AttachIndexBuffer( const unsigned int& bufferRendererID )
	{
		glVertexArrayElementBuffer( mRendererID, bufferRendererID );
	}
}
