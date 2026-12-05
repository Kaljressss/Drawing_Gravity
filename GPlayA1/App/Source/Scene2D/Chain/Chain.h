#pragma once

#include "../App/Source/Scene2D/Procedural Animations/FabrikChain.h"


// Include GLM
#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../Source/System/ImageLoader.h"

#include "../Source/RenderControl/ShaderManager.h"
#include "../Source/Primitives/MeshBuilder.h"

#include "ChainLink.h"

class Chain : public FabrikChain {
public:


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


	Chain(glm::vec2 location, int amtLinks, float chainSize);
};