#pragma once


// Include GLM
#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "Tentacle.h"

#include "../App/Source/Scene2D/Map2D.h"
#include "../App/Source/Scene2D/Pathfinding/Pathfinder.h"

#include "Inputs/MouseController.h"
#include "Inputs/KeyboardController.h"

class TentacleMonster : public CEntity2D
{
public:
	// Init
	bool Init(void);
	// Update
	bool Update(const double dElapsedTime);
	// PreRender
	void PreRender(void);
	// Render
	void Render(void);
	// PostRender
	void PostRender(void);

	void SetPlayerPos(glm::vec2 playerPos) { this->playerPos = playerPos; };

	~TentacleMonster() {
		for (Tentacle* tentacle : tentacles) {
			delete tentacle;
		}
	}
private:

	Pathfinder pathfinder;
	
	CMouseController* mouseController;
	CKeyboardController* keyboardController;

	glm::vec2 playerPos;

	CMap2D* map2D;
	std::vector<Tentacle*> tentacles;

	const int numTentacles = 4;
	const int numLinks = 40;
	const float linkLength = 300.f;

	glm::vec2 velocity = glm::vec2(0.f);

	float raycastDegree = 0.f;

	const float moveSpeed = 2.f;
	const float bodyMoveSpeed = 200.f;

	glm::vec2 momentumPos = glm::vec2(0.f);
	

	const float gravity = 5.f;

	glm::vec2 forcePos = glm::vec2(0.f);

	glm::vec2 targetPos = glm::vec2(0.f);


	int raycastAmt = 90;

	const float movementCd = 0.4f;
	float movementCdTimer = 0.f;

	//glm::vec2 momentumPos = glm::vec2(0.f);

	void SetRaycastDegree(const int raycastAmt);

	bool Raycast(glm::vec2 dir, glm::vec2& intercection);

	bool CheckIntercept(glm::vec2 dir, glm::vec2 origin, glm::vec2 target, glm::vec2 halfSize, glm::vec2& intersectPoint);
};