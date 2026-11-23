#include "rendering/texture.hpp"

#include <glad/glad.h>

namespace TR
{
	void Texture::Load( const std::filesystem::path& filePath ) {}

	void Texture::Create( unsigned int width, unsigned int height, unsigned char* data )
	{
		glCreateTextures( GL_TEXTURE_2D, 1, &mRendererID );
		glTextureStorage2D( mRendererID, 1, GL_RGBA8, width, height );

		glClearTexImage( mRendererID, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr );
	}

	void Texture::Destroy()
	{
		glDeleteTextures( 1, &mRendererID );
	}

	void Texture::BindAsSampler( unsigned int index )
	{
		glBindTextureUnit( index, mRendererID );
	}

	void Texture::BindAsImage( unsigned int index )
	{
		glBindImageTexture( index, mRendererID, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA8 );
	}
}
