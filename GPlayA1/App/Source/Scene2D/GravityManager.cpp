#include "GravityManager.h"

void GravityManager::SetGravity(glm::vec2 gravity)
{
	strength = glm::length(gravity);
	gravityDir = glm::normalize(gravity);
}

void GravityManager::SetDirection(GravityDir dir)
{
	if (dir == GravityDir::UP) {
		gravityDir = glm::vec2{ 0.f, 1.f };
	}
	else if (dir == GravityDir::DOWN) {
		gravityDir = glm::vec2{ 0.f, -1.f };
	}
	else if (dir == GravityDir::LEFT) {
		gravityDir = glm::vec2{ -1.f, 0.f };
	}
	else if (dir == GravityDir::RIGHT) {
		gravityDir = glm::vec2{ 1.f, 0.f };
	}
}
