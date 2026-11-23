#pragma once

namespace TR
{
	class ShaderStorageBuffer
	{
	public:
		void Init( void* data, unsigned int size );
		void Destroy();

		void Bind( unsigned int bindingPoint ) const;

		void PutData( void* data, unsigned int size );

	private:
	private:
		unsigned int mRendererID;
	};
}
