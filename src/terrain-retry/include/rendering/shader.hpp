#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <filesystem>
#include <string>
#include <unordered_map>

namespace TR
{
	struct ShaderLocations
	{
		std::filesystem::path VertexShader;
		std::filesystem::path TesellationControlShader;
		std::filesystem::path TesellationEvalutionShader;
		std::filesystem::path FragmentShader;
	};

	class Shader
	{
	public:
		void Init( const ShaderLocations& shaderLocations );
		void Destroy();

		void Bind() const;
		void UnBind() const;

		template <typename T>
		void SetUniform( const std::string& uniformName, T value )
		{
			static_assert( false );
		}

	private:
		int CreateShader( const std::filesystem::path& filepath, unsigned int shaderType );
		unsigned int GetUniformLocation( const std::string& uniformName );

	private:
		std::unordered_map<std::string, unsigned int> mUniformLocations{};

		unsigned int mRendererID{ 0 };
	};

	template <>
	inline void Shader::SetUniform( const std::string& uniformName, unsigned int value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniform1i( mRendererID, location, value );
	}

	template <>
	inline void Shader::SetUniform( const std::string& uniformName, float value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniform1f( mRendererID, location, value );
	}

	template <>
	inline void Shader::SetUniform( const std::string& uniformName, glm::mat4 value )
	{
		auto location = GetUniformLocation( uniformName );
		glProgramUniformMatrix4fv( mRendererID, location, 1, GL_FALSE, glm::value_ptr( value ) );
	}
}
