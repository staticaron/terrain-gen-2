#include "rendering/texture.hpp"

#include <glad/glad.h>
#include <stb_image/stb_image.h>

namespace TR
{
	void Texture::Load( const std::filesystem::path& filePath )
	{
		auto data = stbi_load( filePath.c_str(), &mWidth, &mHeight, &mChannels, 4 );
		stbi_set_flip_vertically_on_load_thread( true );

		glCreateTextures( GL_TEXTURE_2D, 1, &mRendererID );
		glTextureStorage2D( mRendererID, 1, GL_RGBA8, mWidth, mHeight );

		glTextureParameteri( mRendererID, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
		glTextureParameteri( mRendererID, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
		glTextureParameteri( mRendererID, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE );
		glTextureParameteri( mRendererID, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE );

		glTextureSubImage2D( mRendererID, 0, 0, 0, mWidth, mHeight, GL_RGBA, GL_UNSIGNED_BYTE, data );

		stbi_image_free( data );
	}

	void Texture::Create( unsigned int width, unsigned int height, unsigned char* data )
	{
		glCreateTextures( GL_TEXTURE_2D, 1, &mRendererID );
		glTextureStorage2D( mRendererID, 1, GL_RGBA8, width, height );

		glTextureParameteri( mRendererID, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
		glTextureParameteri( mRendererID, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
		glTextureParameteri( mRendererID, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE );
		glTextureParameteri( mRendererID, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE );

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
