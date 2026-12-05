#include "camera.hpp"

#include "scene.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <imgui.h>

namespace TR
{
	void Camera::Init() {}
	void Camera::Destroy() {}

	void Camera::Update() {}
	void Camera::Render() {}

	void Camera::RenderImGui()
	{
		if ( ImGui::Begin( "Camera Properties" ) )
		{
			ImGui::DragFloat3( "Position", &mPosition[ 0 ] );
			ImGui::DragFloat3( "Rotation", &mRotation[ 0 ] );
			ImGui::DragFloat3( "Scale", &mScale[ 0 ] );
		}
		ImGui::End();
	}

	glm::mat4 Camera::GetViewMatrix() const
	{
		glm::mat4 translationMtx = glm::translate( glm::mat4{ 1.0f }, mPosition );
		glm::mat4 rotationMtx = glm::eulerAngleXYZ( mRotation.x, mRotation.y, mRotation.z );
		glm::mat4 scaleMtx = glm::scale( glm::mat4{ 1.0f }, mScale );

		return translationMtx * rotationMtx * scaleMtx;
	}

	glm::mat4 Camera::GetProjMatrix() const
	{
		auto frameBufferSize = Scene::GetInstance().GetFrameBufferSize();

		/*
		float aspectRatio = float( frameBufferSize.x ) / frameBufferSize.y;
		glm::mat4 projMtx = glm::perspective( glm::radians( 90.0f ), aspectRatio, 1.0f, 100000.0f );
		*/

		return glm::perspective( glm::radians( 60.0f ), float( frameBufferSize.x ) / frameBufferSize.y, 1.0f, 100000.0f );
	}

	glm::mat4 Camera::GetViewProjMatrix() const
	{
		return GetProjMatrix() * GetViewMatrix();
	}

	glm::mat4 Camera::GetMVPMatrix( const glm::mat4& modelMtx ) const
	{
		return GetViewProjMatrix() * modelMtx;
	}
}
