#pragma once

namespace TR
{
	class UniformBuffer
	{
	public:
		void Init( void* data, unsigned int size );
		void Destroy();

		void PutData( void* data, unsigned int size );

		void Bind( unsigned int index ) const;

	private:
	private:
		unsigned int mRendererID{ 0 };
	};
}
