#include "rendering/shader.hpp"

#include "helpers/filereader.hpp"
#include "logger.hpp"

#include <glad/glad.h>

namespace TR
{
	void Shader::Init( const std::filesystem::path& vertPath, const std::filesystem::path& fragPath )
	{
		mRendererID = glCreateProgram();

		auto vertexShader = CreateShader( vertPath, GL_VERTEX_SHADER );
		auto fragmentShader = CreateShader( fragPath, GL_FRAGMENT_SHADER );

		glAttachShader( mRendererID, vertexShader );
		glAttachShader( mRendererID, fragmentShader );

		// Link Shaders into the Program
		glLinkProgram( mRendererID );
		auto programLinked = 0;
		glGetProgramiv( mRendererID, GL_LINK_STATUS, &programLinked );
		if ( programLinked == false )
		{
			int length;
			glGetProgramiv( mRendererID, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetProgramInfoLog( mRendererID, length, &length, msg );

			ERROR( "Failed to link program @ {}\n : {}", vertPath.c_str(), msg );
			return;
		}

		// Validate the program
		glValidateProgram( mRendererID );
		auto programValidated = 0;
		glGetProgramiv( mRendererID, GL_VALIDATE_STATUS, &programValidated );
		if ( programValidated == false )
		{
			int length;
			glGetProgramiv( mRendererID, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetProgramInfoLog( mRendererID, length, &length, msg );

			ERROR( "Failed to validate program @ {}\n : {}", vertPath.c_str(), msg );
			return;
		}

		glDeleteShader( vertexShader );
		glDeleteShader( fragmentShader );
	}

	void Shader::Destroy()
	{
		glDeleteProgram( mRendererID );
	}

	void Shader::Bind() const
	{
		glUseProgram( mRendererID );
	}

	void Shader::UnBind() const
	{
		glUseProgram( 0 );
	}

	int Shader::CreateShader( const std::filesystem::path& filepath, unsigned int shaderType )
	{
		std::string shaderSource = FileReader::GetFileContents( filepath );
		auto shaderSrc = shaderSource.c_str();

		unsigned int shader = glCreateShader( shaderType );
		glShaderSource( shader, 1, &shaderSrc, nullptr );
		glCompileShader( shader );

		auto shaderCompiled = 0;
		glGetShaderiv( shader, GL_COMPILE_STATUS, &shaderCompiled );
		if ( shaderCompiled == false )
		{
			int length;
			glGetShaderiv( shader, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetShaderInfoLog( shader, length, &length, msg );

			ERROR( "Failed to compile shader @ {}\n : {}", filepath.c_str(), msg );
			return -1;
		}

		INFO( "Shader Compiled Successfully @ {}", filepath.c_str() );
		return shader;
	}

	unsigned int Shader::GetUniformLocation( const std::string& uniformName )
	{
		if ( auto existing = mUniformLocations.find( uniformName ); existing != mUniformLocations.end() ) return existing->second;

		unsigned int location = glGetUniformLocation( mRendererID, uniformName.c_str() );
		mUniformLocations[ uniformName ] = location;

		return location;
	};
}
