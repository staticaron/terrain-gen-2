#pragma once

#include <glad/glad.h>

#include <filesystem>
#include <unordered_map>

namespace TR
{
	class ComputeShader
	{
	public:
		void Init( const std::filesystem::path& filepath );
		void Destroy();

		void Bind() const;
		void UnBind() const;

		void Dispatch( unsigned int x, unsigned int y, unsigned int z );

		template <typename T>
		void SetUniform( const std::string& uniformName, T value )
		{
			static_assert( false );
		}

	private:
		std::string GetSource( const std::filesystem::path& path );
		unsigned int GetUniformLocation( const std::string& uniformName );

	private:
		unsigned int mRendererID;

		std::unordered_map<std::string, int> mUniformLocations{};
	};

	template <>
	inline void ComputeShader::SetUniform( const std::string& uniformName, unsigned int value )
	{
		Bind();

		auto location = GetUniformLocation( uniformName );
		glUniform1ui( location, value );
	}

	template <>
	inline void ComputeShader::SetUniform( const std::string& uniformName, float value )
	{
		Bind();

		auto location = GetUniformLocation( uniformName );
		glUniform1f( location, value );
	}
}
