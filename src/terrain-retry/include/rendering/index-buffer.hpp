#pragma once

namespace TR
{
	class IndexBuffer
	{
	public:
		void Init( void* data, unsigned int count );
		void Destroy();

		void Bind() const;
		void UnBind() const;

		unsigned int GetCount() const { return mCount; }
		unsigned int GetRendererID() const { return mRendererID; }

		void PutData( void* data, unsigned int size );

	private:
	private:
		unsigned int mRendererID{ 0 };
		unsigned int mCount{ 0 };
	};
}
