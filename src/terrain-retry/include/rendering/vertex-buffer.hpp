#pragma once

namespace TR
{
	class VertexBuffer
	{
	public:
		void Init( void* data, unsigned int size );
		void Destroy();

		void Bind() const;
		void UnBind() const;

		unsigned int GetRendererID() const { return mRendererID; }

		void PutData( void* data, unsigned int size );

	private:
	private:
		unsigned int mRendererID{ 0 };
	};
}
