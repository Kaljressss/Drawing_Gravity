#pragma once


#include "DesignPatterns\SingletonTemplate.h"

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../App/Source/Scene2D/Map2D.h"

class KeyManager : public CSingletonTemplate<KeyManager> {
	friend CSingletonTemplate;
public:
	int numKeys;
	int totalKeys;

	void RemoveKey() { numKeys++; };

	//void Update();
protected:
	KeyManager();


	CMap2D* map;
};