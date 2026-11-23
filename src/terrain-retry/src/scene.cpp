#include "scene.hpp"

#include "error.hpp"
#include "logger.hpp"

#include <glad/glad.h>

namespace TR
{
	bool Scene::Init()
	{
		glfwSetErrorCallback( Error::LogGLFWErorr );

		if ( !glfwInit() )
		{
			ERROR( "Failed to Init GLFW!" );
			return false;
		}

		mWindow = glfwCreateWindow( 800, 600, "Terrain Retry", nullptr, nullptr );
		if ( mWindow == nullptr )
		{
			ERROR( "Failed to create GLFW window!" );
			return false;
		}

		glfwMakeContextCurrent( mWindow );

		if ( !gladLoadGL() )
		{
			ERROR( "Failed to load Glad!" );
			return false;
		}

		glEnable( GL_DEBUG_OUTPUT );
		glEnable( GL_DEBUG_OUTPUT_SYNCHRONOUS );
		glDebugMessageCallback( Error::LogOpenGLError, nullptr );
		glDebugMessageControl( GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE );

		mComputeShader.Init( RESOURCE_DIR "shaders/sample.compute.glsl" );
		mShaderStorageBuffer.Init( nullptr, sizeof( unsigned int ) * 100 );

		mShaderStorageBuffer.Bind( 0 );

		mComputeShader.SetUniform<unsigned int>( "uGridW", 10 );
		mComputeShader.SetUniform<unsigned int>( "uGridH", 10 );

		mComputeShader.Dispatch( 10, 10, 1 );

		return true;
	}

	void Scene::Destroy()
	{
		glfwDestroyWindow( mWindow );
	}

	void Scene::Run()
	{
		while ( !glfwWindowShouldClose( mWindow ) )
		{
			glClearColor( 0.3f, 0.6f, 0.9f, 1.0f );
			glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

			glfwPollEvents();
			glfwSwapBuffers( mWindow );
		}
	}

	void Scene::Update() {}
	void Scene::Render() {}
	void Scene::RenderImGui() {}
}
