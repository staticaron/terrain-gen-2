#include "rendering/shader-storage-buffer.hpp"

#include <glad/glad.h>

namespace TR
{
	void ShaderStorageBuffer::Init( void* data, unsigned int size )
	{
		glCreateBuffers( 1, &mRendererID );
		glNamedBufferStorage( mRendererID, size, data, GL_DYNAMIC_STORAGE_BIT );
	}

	void ShaderStorageBuffer::Destroy()
	{
		glDeleteBuffers( 1, &mRendererID );
	}

	void ShaderStorageBuffer::Bind( unsigned int bindingPoint ) const
	{
		glBindBufferBase( GL_SHADER_STORAGE_BUFFER, bindingPoint, mRendererID );
	}

	void ShaderStorageBuffer::PutData( void* data, unsigned int size )
	{
		glNamedBufferSubData( mRendererID, 0, size, data );
	}
}
