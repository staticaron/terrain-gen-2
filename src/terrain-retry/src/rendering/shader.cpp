#include "rendering/shader.hpp"

#include "helpers/filereader.hpp"
#include "logger.hpp"

#include <glad/glad.h>

namespace TR
{
	void Shader::Init( const ShaderLocations& shaderLocations )
	{
		mRendererID = glCreateProgram();

		int vertexShader{ -1 }, fragmentShader{ -1 }, tessEvaluationShader{ -1 }, tessControlShader{ -1 };

		if ( shaderLocations.VertexShader != "" )
		{
			vertexShader = CreateShader( shaderLocations.VertexShader, GL_VERTEX_SHADER );
			glAttachShader( mRendererID, vertexShader );
		}

		if ( shaderLocations.FragmentShader != "" )
		{
			fragmentShader = CreateShader( shaderLocations.FragmentShader, GL_FRAGMENT_SHADER );
			glAttachShader( mRendererID, fragmentShader );
		}

		if ( shaderLocations.TesellationControlShader != "" )
		{
			tessControlShader = CreateShader( shaderLocations.TesellationControlShader, GL_TESS_CONTROL_SHADER );
			glAttachShader( mRendererID, tessControlShader );
		}

		if ( shaderLocations.TesellationEvalutionShader != "" )
		{
			tessEvaluationShader = CreateShader( shaderLocations.TesellationEvalutionShader, GL_TESS_EVALUATION_SHADER );
			glAttachShader( mRendererID, tessEvaluationShader );
		}

		glLinkProgram( mRendererID );
		auto programLinked = 0;
		glGetProgramiv( mRendererID, GL_LINK_STATUS, &programLinked );
		if ( programLinked == false )
		{
			int length;
			glGetProgramiv( mRendererID, GL_INFO_LOG_LENGTH, &length );

			char* msg = static_cast<char*>( alloca( sizeof( char ) * length ) );
			glGetProgramInfoLog( mRendererID, length, &length, msg );

			ERROR( "Failed to link program @ {}\n : {}", shaderLocations.VertexShader.c_str(), msg );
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

			ERROR( "Failed to validate program @ {}\n : {}", shaderLocations.VertexShader.c_str(), msg );
			return;
		}

		if ( vertexShader != -1 ) glDeleteShader( vertexShader );
		if ( vertexShader != -1 ) glDeleteShader( fragmentShader );
		if ( tessControlShader != -1 ) glDeleteShader( tessControlShader );
		if ( tessEvaluationShader != -1 ) glDeleteShader( tessEvaluationShader );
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

			ASSERT( false, "Failed to compile shader @ {} \n:Reason : {}", filepath.c_str(), msg );
			return -1;
		}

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
