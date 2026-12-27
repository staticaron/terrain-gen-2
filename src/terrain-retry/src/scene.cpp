#include "scene.hpp"

#include "error.hpp"
#include "logger.hpp"
#include "managers/imgui-manager.hpp"
#include <cstring>

#define GLM_ENABLE_EXPERIMENTAL
#include <glad/glad.h>
#include <glm/gtx/euler_angles.hpp>
#include <imgui.h>
#include <ImGuizmo.h>

namespace TR
{
	constexpr float TransformUniformBufferSize = sizeof( glm::mat4 ) * 2 + sizeof( glm::vec4 );
	constexpr float TerrainUniformBufferSize = sizeof( float ) * 5;
	constexpr float PlayerUniformBufferSize = sizeof( glm::vec4 );
	constexpr float LightingUniformBufferSize = 1.0f;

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

		glfwWindowHint( GLFW_CLIENT_API, GLFW_OPENGL_API );
		glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 4 );
		glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 6 );
		glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );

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

		auto version = glfwGetVersionString();
		INFO( "OpenGL Version : {}", version );

		auto renderer = ( char* )glGetString( GL_RENDERER );
		INFO( "Renderer : {}", renderer );

		glDebugMessageCallback( Error::LogOpenGLError, nullptr );
		glDebugMessageControl( GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE );

		glEnable( GL_DEBUG_OUTPUT );
		glEnable( GL_DEBUG_OUTPUT_SYNCHRONOUS );
		glDebugMessageCallback( Error::LogOpenGLError, nullptr );
		glDebugMessageControl( GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE );

		glEnable( GL_DEPTH_TEST );
		glEnable( GL_CULL_FACE );
		glCullFace( GL_BACK );

		mCamera.Init();

		mFrameBuffer.Init( 800, 600 );

		// Initialize the uniform buffers for data storage
		mCameraUB.Init( nullptr, TransformUniformBufferSize );
		mPlayerUB.Init( nullptr, PlayerUniformBufferSize );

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
		UpdateCameraUniformBuffer();

		const auto& terrainProperties = mTerrainSpawner.GetTerrainProperties();

		glm::ivec2 playerGridIndex = { mPlayerPosition.x / ( terrainProperties.Size.x * terrainProperties.PatchCount.x ), mPlayerPosition.z / ( terrainProperties.Size.y * terrainProperties.PatchCount.y ) };
		if ( playerGridIndex != mPlayerGridIndex )
		{
			mPlayerGridIndex = playerGridIndex;
			mTerrainSpawner.SetPlayerGridIndex( mPlayerGridIndex );
		}
	}

	void Scene::Render()
	{
		mCameraUB.Bind( 0 );
		mPlayerUB.Bind( 1 );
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
				UpdateCameraUniformBuffer();
			}

			ImGuizmo::Enable( true );
			ImGuizmo::SetOrthographic( false );
			ImGuizmo::SetDrawlist( ImGui::GetWindowDrawList() );

			float windowWidth = ImGui::GetWindowWidth();
			float windowHeight = ImGui::GetWindowHeight();

			ImGuiIO& io = ImGui::GetIO();
			ImGuizmo::SetRect( ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, windowWidth, windowHeight );

			// Create a model matrix from the player transform data
			glm::mat4 modelMtx = glm::mat4( 1.0f );
			ImGuizmo::RecomposeMatrixFromComponents( glm::value_ptr( mPlayerPosition ), glm::value_ptr( mPlayerRotation ), glm::value_ptr( mPlayerScale ), glm::value_ptr( modelMtx ) );

			glm::mat4 modelMtxPrev = modelMtx;

			auto viewMtx = mCamera.GetViewMatrix();
			auto projMtx = mCamera.GetProjMatrix();

			ImGuizmo::Manipulate( glm::value_ptr( viewMtx ), glm::value_ptr( projMtx ), ImGuizmo::TRANSLATE, ImGuizmo::WORLD, glm::value_ptr( modelMtx ) );

			if ( modelMtx != modelMtxPrev )
			{
				ImGuizmo::DecomposeMatrixToComponents( glm::value_ptr( modelMtx ), glm::value_ptr( mPlayerPosition ), glm::value_ptr( mPlayerRotation ), glm::value_ptr( mPlayerScale ) );
				UpdatePlayerPositionUniformBuffer();
			}
		}
		ImGui::End();

		if ( ImGui::Begin( "Player Properties" ) )
		{
			if ( ImGui::DragFloat3( "Position", &mPlayerPosition[ 0 ] ) ) UpdatePlayerPositionUniformBuffer();
		}
		ImGui::End();

		mCamera.RenderImGui();
		mTerrainSpawner.RenderImGui();

		mImGuiManager.RenderFrame();
	}

	// Update the Camera Data UB
	//
	//
	void Scene::UpdateCameraUniformBuffer()
	{
		auto viewMtx = mCamera.GetViewMatrix();
		auto projMtx = mCamera.GetProjMatrix();

		std::byte* data = ( std::byte* )alloca( TransformUniformBufferSize );
		std::memset( data, 0, sizeof( TransformUniformBufferSize ) );

		std::memcpy( data + 0, &viewMtx, sizeof( glm::mat4 ) );
		std::memcpy( data + 64, &projMtx, sizeof( glm::mat4 ) );
		std::memcpy( data + 128, &mCamera.GetPosition(), sizeof( glm::vec4 ) );

		mCameraUB.PutData( data, TransformUniformBufferSize );
	}

	// Update the Player Position UB
	//
	//
	void Scene::UpdatePlayerPositionUniformBuffer()
	{
		std::byte* data = ( std::byte* )alloca( PlayerUniformBufferSize );
		std::memset( data, 0, PlayerUniformBufferSize );

		std::memcpy( data, &mPlayerPosition[ 0 ], PlayerUniformBufferSize );

		mPlayerUB.PutData( data, PlayerUniformBufferSize );
	}
}
