#pragma once

#include "Chain.h"

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../App/Source/Scene2D/Map2D.h"

#include "../App/Source/Scene2D/GravityManager.h"

class ChainSpawner : public CEntity2D {
public:
	bool Init() override;

	bool Update(const double dt) override;

	void Render();

private:
	CMap2D* map;

	std::vector<Chain*> chains;

	const float chainLength = 100.f;
	const int linkAmt = 15;

	GravityManager* gravity;
};