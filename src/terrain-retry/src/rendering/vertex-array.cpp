#include "rendering/vertex-array.hpp"

#include "rendering/index-buffer.hpp"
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

	void VertexArray::AttachIndexBuffer( const IndexBuffer& indexBuffer )
	{
		glVertexArrayElementBuffer( mRendererID, indexBuffer.GetRendererID() );
	}

	void VertexArray::AttachVertexBuffer( const VertexBuffer& vertexBuffer, unsigned int bindingIndex, unsigned int stride )
	{
		glVertexArrayVertexBuffer( mRendererID, bindingIndex, vertexBuffer.GetRendererID(), 0, stride );
	}
}
