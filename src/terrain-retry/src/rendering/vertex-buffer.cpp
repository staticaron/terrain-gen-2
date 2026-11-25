#include "rendering/vertex-buffer.hpp"

#include <glad/glad.h>

namespace TR
{
	void VertexBuffer::Init( void* data, unsigned int size )
	{
		glCreateBuffers( 1, &mRendererID );
		glNamedBufferStorage( mRendererID, size, data, GL_DYNAMIC_STORAGE_BIT );
	}

	void VertexBuffer::Destroy()
	{
		glDeleteBuffers( 1, &mRendererID );
	}

	void VertexBuffer::Bind() const
	{
		glBindBuffer( GL_ARRAY_BUFFER, mRendererID );
	}
	void VertexBuffer::UnBind() const
	{
		glBindBuffer( GL_ARRAY_BUFFER, 0 );
	}

	void VertexBuffer::PutData( void* data, unsigned int size )
	{
		glNamedBufferSubData( mRendererID, 0, size, data );
	}
}
