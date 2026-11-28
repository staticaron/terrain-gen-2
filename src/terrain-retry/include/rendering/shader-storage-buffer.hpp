#pragma once

namespace TR
{
	class ShaderStorageBuffer
	{
	public:
		void Init( void* data, unsigned int count, unsigned int stride );
		void Destroy();

		void Bind( unsigned int bindingPoint ) const;

		unsigned int GetRendererID() const { return mRendererID; }
		unsigned int GetStride() const { return mStride; }

		void PutData( void* data, unsigned int size );

	private:
	private:
		unsigned int mRendererID{ 0 };
		unsigned int mStride{ 0 };
	};
}
