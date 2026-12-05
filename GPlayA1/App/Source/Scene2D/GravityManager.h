#pragma once

#include "DesignPatterns\SingletonTemplate.h"

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include "System\ImageLoader.h"

class GravityManager : public CSingletonTemplate<GravityManager>
{
	friend CSingletonTemplate<GravityManager>;
private:
	glm::vec2 gravityDir = glm::vec2{ 0.f, -1.f };
	float strength = 100.f;

	//unsigned int gravityImGuiSprite;
public:
	enum class GravityDir {
		UP,
		DOWN,
		LEFT,
		RIGHT
	};

	void SetGravity(glm::vec2 gravity);

	void SetDirection(glm::vec2 gravityDir) { this->gravityDir = glm::normalize(gravityDir); };
	void SetDirection(GravityDir dir);
	void SetStrength(float strength) { this->strength = strength; };
	glm::vec2 GetGravity() { return gravityDir * strength; }
	glm::vec2 GetGravityDir() {
		return gravityDir;
	};



	GravityManager() {
		//gravityImGuiSprite = CImageLoader::LoadTextureGetID("")
	}

	//virtual ~GravityManager(void) noexcept;
};