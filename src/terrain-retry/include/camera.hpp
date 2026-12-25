#pragma once

#include <glm/glm.hpp>

namespace TR
{
	class Camera
	{
	public:
		void Init();
		void Destroy();

		void Update();
		void Render();
		void RenderImGui();

		glm::mat4 GetViewMatrix() const;
		glm::mat4 GetProjMatrix() const;

		glm::mat4 GetViewProjMatrix() const;

		glm::mat4 GetMVPMatrix( const glm::mat4& modelMtx ) const;

		const glm::vec3& GetPosition() const { return mPosition; }

	private:
	private:
		glm::vec3 mPosition{ -30.0f, -30.0f, -100.0f };
		glm::vec3 mRotation{ -1.550f, 0.0f, 0.0f };
		glm::vec3 mScale{ 1.0f };
	};
}
