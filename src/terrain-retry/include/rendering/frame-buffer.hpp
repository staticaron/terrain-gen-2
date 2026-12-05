#pragma once

#include "rendering/texture.hpp"

#include <glm/glm.hpp>

namespace TR
{
	class FrameBuffer
	{
	public:
		bool Init( unsigned int width, unsigned int height );
		void Destroy();

		void Bind() const;
		void UnBind() const;

		bool SetSize( unsigned int width, unsigned int height );
		glm::ivec2 GetSize() const { return glm::ivec2{ mWidth, mHeight }; };

		unsigned int GetColorTextureID() const { return mColorTextureID.GetRendererID(); }

	private:
		void Resize( unsigned int widht, unsigned int height );

	private:
		unsigned int mFrameBufferID{ 0 };
		unsigned int mRenderBufferID{ 0 };

		Texture mColorTextureID{};

		unsigned int mWidth{ 800 }, mHeight{ 600 };
	};
}
