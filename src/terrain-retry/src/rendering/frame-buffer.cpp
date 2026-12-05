#include "rendering/frame-buffer.hpp"

#include "logger.hpp"

#include <glad/glad.h>

namespace TR
{
	bool FrameBuffer::Init( unsigned int width, unsigned int height )
	{
		mWidth = width;
		mHeight = height;

		glCreateFramebuffers( 1, &mFrameBufferID );

		mColorTextureID.Create( width, height, nullptr, GL_LINEAR );

		// Create Depth Render Buffer
		glCreateRenderbuffers( 1, &mRenderBufferID );
		glNamedRenderbufferStorage( mRenderBufferID, GL_DEPTH_COMPONENT24, width, height );

		// Attach the Color Image and Depth RenderBuffer to the Frame Buffer
		glNamedFramebufferTexture( mFrameBufferID, GL_COLOR_ATTACHMENT0, mColorTextureID.GetRendererID(), 0 );
		glNamedFramebufferRenderbuffer( mFrameBufferID, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, mRenderBufferID );

		auto status = glCheckNamedFramebufferStatus( mFrameBufferID, GL_FRAMEBUFFER );
		if ( status != GL_FRAMEBUFFER_COMPLETE )
		{
			ERROR( "Failed to Create Frame Buffer!" );
			return false;
		}

		return true;
	}

	void FrameBuffer::Destroy()
	{
		mColorTextureID.Destroy();

		glDeleteRenderbuffers( 1, &mRenderBufferID );
		glDeleteFramebuffers( 1, &mFrameBufferID );
	}

	void FrameBuffer::Bind() const
	{
		glBindFramebuffer( GL_FRAMEBUFFER, mFrameBufferID );
	}

	void FrameBuffer::UnBind() const
	{
		glBindFramebuffer( GL_FRAMEBUFFER, 0 );
	}

	bool FrameBuffer::SetSize( unsigned int width, unsigned int height )
	{
		if ( width != mWidth || height != mHeight )
		{
			Resize( width, height );
			return true;
		}

		return false;
	}

	void FrameBuffer::Resize( unsigned int width, unsigned int height )
	{
		Destroy();
		Init( width, height );

		INFO( "Resizing Frame Buffer X: {}, Y: {}", width, height );
	}
}
