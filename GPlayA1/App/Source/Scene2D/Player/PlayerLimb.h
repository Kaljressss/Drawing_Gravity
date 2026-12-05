#pragma once

#include "../App/Source/Scene2D/Procedural Animations/IKChain.h"

#include "PlayerBone.h"

class PlayerLimb : public IKChain {
public:
	PlayerLimb(float bone0Length, float bone1Length, glm::vec2 startPos);

	void PreRender();
	void Render();
	void PostRender();

	bool Update(const double dt);

	void SetLink(PotentialLinks newLink) { currLink = newLink; };

private:
	glm::vec2 targetPos;
	glm::vec2 currEnd;

	PotentialLinks currLink;
};