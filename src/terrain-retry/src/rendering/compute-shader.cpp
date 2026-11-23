#include "rendering/compute-shader.hpp"

#include "logger.hpp"

#include <glad/glad.h>

#include <fstream>

namespace TR
{
	void ComputeShader::Init( const std::filesystem::path& filepath )
	{
		mRendererID = glCreateProgram();

		auto sourceStr = GetSource( filepath );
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

			ERROR( "Failed to compile shader : {}", msg );
			return;
		}

		glAttachShader( mRendererID, computeShader );
		glLinkProgram( mRendererID );
		glValidateProgram( mRendererID );

		auto programValidated = 0;
		glGetProgramiv( mRendererID, GL_VALIDATE_STATUS, &programValidated );
		if ( programValidated == false )
		{
			int length;
			glGetProgramiv( mRendererID, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetProgramInfoLog( mRendererID, length, &length, msg );

			ERROR( "Failed to validate program : {}", msg );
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

	std::string ComputeShader::GetSource( const std::filesystem::path& path )
	{
		std::ifstream file( path.c_str() );
		ASSERT( file.is_open(), "Failed to open shader file @ {}", path.c_str() );

		std::stringstream ss;

		std::string line;
		while ( std::getline( file, line ) )
			ss << line << "\n";

		return ss.str();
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
