#pragma once

#include "logger.hpp"

#include <glad/glad.h>

#include <iostream>
#include <signal.h>

namespace TR
{
	class Error
	{
	public:
		static void LogOpenGLError( GLenum source, GLenum type, unsigned int id, GLenum severity, GLsizei length, const char* message, const void* userParam )
		{
			if ( id == 131169 || id == 131185 || id == 131218 || id == 131204 ) return;

			ERROR( "---------------" );
			ERROR( "Debug message ({}) : {}", id, message );

			raise( SIGTRAP );

			switch ( source )
			{
			case GL_DEBUG_SOURCE_API:
				ERROR( "Source: API" );
				break;
			case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
				ERROR( "Source: Window System" );
				break;
			case GL_DEBUG_SOURCE_SHADER_COMPILER:
				ERROR( "Source: Shader Compiler" );
				break;
			case GL_DEBUG_SOURCE_THIRD_PARTY:
				ERROR( "Source: Third Party" );
				break;
			case GL_DEBUG_SOURCE_APPLICATION:
				ERROR( "Source: Application" );
				break;
			case GL_DEBUG_SOURCE_OTHER:
				ERROR( "Source: Other" );
				break;
			}

			switch ( type )
			{
			case GL_DEBUG_TYPE_ERROR:
				ERROR( "Type: Error" );
				break;
			case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
				ERROR( "Type: Deprecated Behaviour" );
				break;
			case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
				ERROR( "Type: Undefined Behaviour" );
				break;
			case GL_DEBUG_TYPE_PORTABILITY:
				ERROR( "Type: Portability" );
				break;
			case GL_DEBUG_TYPE_PERFORMANCE:
				ERROR( "Type: Performance" );
				break;
			case GL_DEBUG_TYPE_MARKER:
				ERROR( "Type: Marker" );
				break;
			case GL_DEBUG_TYPE_PUSH_GROUP:
				ERROR( "Type: Push Group" );
				break;
			case GL_DEBUG_TYPE_POP_GROUP:
				ERROR( "Type: Pop Group" );
				break;
			case GL_DEBUG_TYPE_OTHER:
				ERROR( "Type: Other" );
				break;
			}

			switch ( severity )
			{
			case GL_DEBUG_SEVERITY_HIGH:
				ERROR( "Severity: high" );
				break;
			case GL_DEBUG_SEVERITY_MEDIUM:
				ERROR( "Severity: medium" );
				break;
			case GL_DEBUG_SEVERITY_LOW:
				ERROR( "Severity: low" );
				break;
			case GL_DEBUG_SEVERITY_NOTIFICATION:
				ERROR( "Severity: notification" );
				break;
			}

			std::cout << std::endl;
		}

		static void LogGLFWErorr( int code, const char* message ) { ERROR( "GLFW ERROR, \nCode {} \nMessage {}", code, message ); }
	};
}
