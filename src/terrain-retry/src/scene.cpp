#include "scene.hpp"

#include "error.hpp"
#include "logger.hpp"
#include "managers/imgui-manager.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glad/glad.h>
#include <glm/gtx/euler_angles.hpp>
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

		int count;
		auto monitor = glfwGetMonitors( &count );
		auto videoMode = glfwGetVideoMode( monitor[ 0 ] );

		mWindow = glfwCreateWindow( 800, 600, "Terrain Retry", nullptr, nullptr );
		if ( mWindow == nullptr )
		{
			ERROR( "Failed to create GLFW window!" );
			return false;
		}

		glfwMaximizeWindow( mWindow );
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

		mCamera.Init();

		mFrameBuffer.Init( 800, 600 );

		mRenderer.Init();
		mImGuiManager.Init( mWindow );

		mTerrainSpawner.Init();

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
			Update();

			mFrameBuffer.Bind();

			glClearColor( 0.3f, 0.6f, 0.9f, 1.0f );
			glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

			Render();

			mFrameBuffer.UnBind();

			glClearColor( 0.1f, 0.3f, 0.6f, 1.0f );
			glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

			RenderImGui();

			glfwPollEvents();
			glfwSwapBuffers( mWindow );
		}
	}

	void Scene::Update()
	{
		UpdateTransformUniformBuffers();
		UpdateLightingUniformBuffers();
	}

	void Scene::Render()
	{
		mTerrainSpawner.Render( mRenderer );
	}

	void Scene::RenderImGui()
	{
		mImGuiManager.StartFrame();

		if ( ImGui::Begin( "Viewport" ) )
		{
			auto windowSize = ImGui::GetWindowSize();
			ImGui::Image( mFrameBuffer.GetColorTextureID(), windowSize );

			auto framebufferChanged = mFrameBuffer.SetSize( windowSize.x, windowSize.y );
			if ( framebufferChanged )
			{
				glViewport( 0, 0, windowSize.x, windowSize.y );
				UpdateTransformUniformBuffers();
			}
		}
		ImGui::End();

		mCamera.RenderImGui();
		mTerrainSpawner.RenderImGui();

		mImGuiManager.RenderFrame();
	}

	void Scene::UpdateTransformUniformBuffers()
	{
		auto viewMtx = mCamera.GetViewMatrix();
		auto projMtx = mCamera.GetProjMatrix();
		glm::mat4 transformationMtx[] = { viewMtx, projMtx };

		mTransformUB.Init( &transformationMtx, sizeof( glm::mat4 ) * 2 );
		mTransformUB.Bind( 0 );
	}

	void Scene::UpdateLightingUniformBuffers() {}
}
