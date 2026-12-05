#pragma once

#include "../App/Source/Scene2D/Procedural Animations/FabrikChain.h"

#include "Primitives/Entity2D.h"

#include "PlayerSegment.h"
#include "../App/Source/Scene2D/Map2D.h"

class PlayerBody : public FabrikChain {
public:


	// Init
	bool Init(void);

	// Reset
	bool Reset(void);

	// Update
	bool Update(const double dElapsedTime);

	// PreRender
	void PreRender(void);

	// Render
	void Render(void);

	// PostRender
	void PostRender(void);

	void SetTarget(glm::vec2 target) { targetPos = target; }

	PlayerBody(glm::vec2 startPos, int numNodes, float length, float startSize, float endSize);

private:
	glm::vec2 targetPos;
	float bodyMoveSpd = 0.5f;

	CMap2D* map;
};