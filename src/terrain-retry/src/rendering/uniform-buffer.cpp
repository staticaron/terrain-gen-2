#include "rendering/uniform-buffer.hpp"

#include <glad/glad.h>

namespace TR
{
	void UniformBuffer::Init( void* data, unsigned int size )
	{
		glCreateBuffers( 1, &mRendererID );
		glNamedBufferStorage( mRendererID, size, data, GL_DYNAMIC_STORAGE_BIT );
	}

	void UniformBuffer::Destroy()
	{
		glDeleteBuffers( 1, &mRendererID );
	}

	void UniformBuffer::PutData( void* data, unsigned int size )
	{
		glNamedBufferSubData( mRendererID, 0, size, data );
	}

	void UniformBuffer::Bind( unsigned int index ) const
	{
		glBindBufferBase( GL_UNIFORM_BUFFER, index, mRendererID );
	}
}
