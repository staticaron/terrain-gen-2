#include "scene.hpp"

#include "error.hpp"
#include "logger.hpp"
#include "managers/imgui-manager.hpp"

#include <glad/glad.h>
#include <imgui.h>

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

		mImGuiManager.Init( mWindow );

		mTerrain.Init();

		return true;
	}

	void Scene::Destroy()
	{
		mImGuiManager.Destroy();
		glfwDestroyWindow( mWindow );
	}

	void Scene::Run()
	{
		while ( !glfwWindowShouldClose( mWindow ) )
		{
			glClearColor( 0.3f, 0.6f, 0.9f, 1.0f );
			glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

			Render();
			RenderImGui();

			glfwPollEvents();
			glfwSwapBuffers( mWindow );
		}
	}

	void Scene::Update() {}

	void Scene::Render()
	{
		mTerrain.Render();
	}

	void Scene::RenderImGui()
	{
		mImGuiManager.StartFrame();

		mTerrain.RenderImGui();

		mImGuiManager.RenderFrame();
	}

}
