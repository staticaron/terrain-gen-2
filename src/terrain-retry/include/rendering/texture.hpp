#pragma once

#include <glad/glad.h>

#include <filesystem>

namespace TR
{
	class Texture
	{
	public:
		void Load( const std::filesystem::path& filePath );
		void Create( unsigned int width, unsigned int height, unsigned char* data = nullptr, unsigned int filterType = GL_LINEAR, unsigned int internalFormat = GL_RGBA8 );

		void Destroy();

		unsigned int GetRendererID() const { return mRendererID; }

		void BindAsSampler( unsigned int index );
		void BindAsImage( unsigned int index );

	private:
	private:
		unsigned int mRendererID{ 0 };
		int mWidth{ 0 }, mHeight{ 0 }, mChannels{ 0 };
	};
}
