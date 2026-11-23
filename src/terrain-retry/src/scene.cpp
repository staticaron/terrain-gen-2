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

		mComputeShader.Init( RESOURCE_DIR "shaders/sample.compute.glsl" );
		mTexture.Create( 10, 10, nullptr );

		RefreshNoise();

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
	void Scene::Render() {}

	void Scene::RenderImGui()
	{
		mImGuiManager.StartFrame();

		ImGui::ShowDemoWindow();

		bool changed = false;
		if ( ImGui::Begin( "Noise Properties" ) )
		{
			changed = changed || ImGui::DragScalar( "Image Width", ImGuiDataType_U32, &mNoiseProperties.mGridW );
			changed = changed || ImGui::DragScalar( "Image Height", ImGuiDataType_U32, &mNoiseProperties.mGridH );
			ImGui::Spacing();

			changed = changed || ImGui::DragScalar( "Octaves", ImGuiDataType_U32, &mNoiseProperties.mOctaves );
			changed = changed || ImGui::DragFloat( "Frequency", &mNoiseProperties.mFrequency );
			changed = changed || ImGui::DragFloat( "Lacunarity", &mNoiseProperties.mLacunarity );
			changed = changed || ImGui::DragFloat( "Max Height", &mNoiseProperties.mMaxHeight );
		}
		ImGui::End();

		if ( changed )
		{
			RefreshNoise();
		}

		ImGui::Image( mTexture.GetRendererID(), ImVec2{ 400, 400 } );

		mImGuiManager.RenderFrame();
	}

	void Scene::RefreshNoise()
	{
		mTexture.Destroy();
		mTexture.Create( mNoiseProperties.mGridW, mNoiseProperties.mGridH );

		mTexture.BindAsImage( 0 );

		mComputeShader.SetUniform<unsigned int>( "uGridW", mNoiseProperties.mGridW );
		mComputeShader.SetUniform<unsigned int>( "uGridH", mNoiseProperties.mGridH );

		mComputeShader.SetUniform<unsigned int>( "uOctaves", mNoiseProperties.mOctaves );
		mComputeShader.SetUniform<float>( "uFrequency", mNoiseProperties.mFrequency );
		mComputeShader.SetUniform<float>( "uLacunarity", mNoiseProperties.mLacunarity );
		mComputeShader.SetUniform<float>( "uGain", mNoiseProperties.mGain );

		mComputeShader.SetUniform<float>( "uXOffset", mNoiseProperties.mXOffset );
		mComputeShader.SetUniform<float>( "uYOffset", mNoiseProperties.mYOffset );

		mComputeShader.Dispatch( mNoiseProperties.mGridW, mNoiseProperties.mGridH, 1 );
	}
}
