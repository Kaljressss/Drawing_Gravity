#pragma once

#include "../App/Source/Scene2D/Procedural Animations/FabrikNode.h"


// Include GLM
#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../Source/System/ImageLoader.h"

#include "../Source/RenderControl/ShaderManager.h"
#include "../Source/Primitives/MeshBuilder.h"

class ChainLink : public FabrikNode {
private:
	float size;

	//float length;

	unsigned int linkSprite;

public:
	ChainLink(glm::vec2 pos, float size, float length);

	// Init
	bool Init(void);

	// Reset
	bool Reset(void);

	// Update
	bool Update(const double dt);

	// PreRender
	void PreRender(void);

	// Render
	void Render(void);

	// PostRender
	void PostRender(void);
};