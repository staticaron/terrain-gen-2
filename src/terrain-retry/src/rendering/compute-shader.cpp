#include "rendering/compute-shader.hpp"

#include "helpers/filereader.hpp"
#include "logger.hpp"

#include <glad/glad.h>

namespace TR
{
	void ComputeShader::Init( const std::filesystem::path& filepath )
	{
		mRendererID = glCreateProgram();

		auto sourceStr = FileReader::GetFileContents( filepath );
		auto source = sourceStr.c_str();

		unsigned int computeShader = glCreateShader( GL_COMPUTE_SHADER );
		glShaderSource( computeShader, 1, &source, nullptr );
		glCompileShader( computeShader );

		auto shaderCompiled = 0;
		glGetShaderiv( computeShader, GL_COMPILE_STATUS, &shaderCompiled );
		if ( shaderCompiled == false )
		{
			int length;
			glGetShaderiv( computeShader, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetShaderInfoLog( computeShader, length, &length, msg );

			ERROR( "Failed to compile shader @ {}", filepath.c_str() );
			ERROR( "Message {}", msg );
			return;
		}

		glAttachShader( mRendererID, computeShader );

		glLinkProgram( mRendererID );
		auto programLinked = 0;
		glGetProgramiv( mRendererID, GL_LINK_STATUS, &programLinked );
		if ( programLinked == 0 )
		{
			int length;
			glGetProgramiv( mRendererID, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetProgramInfoLog( mRendererID, length, &length, msg );

			ERROR( "Failed to Link Program @ {}", filepath.c_str() );
			ERROR( "Error : {}", msg );
			return;
		}

		glValidateProgram( mRendererID );

		auto programValidated = 0;
		glGetProgramiv( mRendererID, GL_VALIDATE_STATUS, &programValidated );
		if ( programValidated == false )
		{
			int length;
			glGetProgramiv( mRendererID, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetProgramInfoLog( mRendererID, length, &length, msg );

			ERROR( "Failed to Validate Program @ {}", filepath.c_str() );
			ERROR( "Error : {}", msg );
			return;
		}

		glDeleteShader( computeShader );
	}

	void ComputeShader::Destroy()
	{
		glDeleteProgram( mRendererID );
	}

	void ComputeShader::Bind() const
	{
		glUseProgram( mRendererID );
	}

	void ComputeShader::UnBind() const
	{
		glUseProgram( mRendererID );
	}

	void ComputeShader::Dispatch( unsigned int x, unsigned int y, unsigned int z )
	{
		Bind();
		glDispatchCompute( x, y, z );
	}

	unsigned int ComputeShader::GetUniformLocation( const std::string& uniformName )
	{
		if ( auto existing = mUniformLocations.find( uniformName ); existing != mUniformLocations.end() )
		{
			return existing->second;
		}

		auto location = glGetUniformLocation( mRendererID, uniformName.c_str() );
		mUniformLocations[ uniformName ] = location;

		return location;
	}
}
