#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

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
		unsigned int GetUniformLocation( const std::string& uniformName );

	private:
		unsigned int mRendererID;

		std::unordered_map<std::string, int> mUniformLocations{};
	};

	template <>
	inline void ComputeShader::SetUniform( const std::string& uniformName, unsigned int value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniform1ui( mRendererID, location, value );
	}

	template <>
	inline void ComputeShader::SetUniform( const std::string& uniformName, float value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniform1f( mRendererID, location, value );
	}

	template <>
	inline void ComputeShader::SetUniform( const std::string& uniformName, glm::vec2 value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniform2f( mRendererID, location, value.x, value.y );
	}

	template <>
	inline void ComputeShader::SetUniform( const std::string& uniformName, glm::vec3 value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniform3f( mRendererID, location, value.x, value.y, value.z );
	}
}
