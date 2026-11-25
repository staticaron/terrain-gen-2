#include "rendering/index-buffer.hpp"

#include <glad/glad.h>

namespace TR
{
	void IndexBuffer::Init( void* data, unsigned int count )
	{
		glCreateBuffers( 1, &mRendererID );
		glNamedBufferStorage( mRendererID, sizeof( unsigned int ) * count, data, GL_DYNAMIC_STORAGE_BIT );

		mCount = count;
	}

	void IndexBuffer::Destroy()
	{
		glDeleteBuffers( 1, &mRendererID );
	}

	void IndexBuffer::Bind() const
	{
		glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, mRendererID );
	}

	void IndexBuffer::UnBind() const
	{
		glBindBuffer( GL_ELEMENT_ARRAY_BUFFER, 0 );
	}

	void IndexBuffer::PutData( void* data, unsigned int size )
	{
		glNamedBufferSubData( mRendererID, 0, size, data );
	}
}
