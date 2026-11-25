#pragma once

#include <glad/glad.h>

#include <filesystem>
#include <string>
#include <unordered_map>

namespace TR
{
	class Shader
	{
	public:
		void Init( const std::filesystem::path& vertPath, const std::filesystem::path& fragPath );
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
	inline void Shader::SetUniform( const std::string& uniformName, float value )
	{
		Bind();

		auto location = GetUniformLocation( uniformName );
		glUniform1f( location, value );
	}
}
