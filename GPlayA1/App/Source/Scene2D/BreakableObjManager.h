#pragma once


#include "DesignPatterns\SingletonTemplate.h"

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../App/Source/Scene2D/Map2D.h"

class BreakableObjManager : public CSingletonTemplate<BreakableObjManager> {
	friend CSingletonTemplate;
public:

	void ToggleLever();
private:
	bool leverOn;
	std::vector<glm::vec2> blockPos;

	CMap2D* map;

	BreakableObjManager();
};
