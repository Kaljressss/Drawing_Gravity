#pragma once

// Include GLEW
#ifndef GLEW_STATIC
#include <GL/glew.h>
#define GLEW_STATIC
#endif
// Include GLM
#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../Source/System/ImageLoader.h"

#include "../Source/RenderControl/ShaderManager.h"
#include "../Source/Primitives/MeshBuilder.h"

#include <cmath>


class TentacleLink : public CEntity2D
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

	void RenderEnd(void);
	// PostRender
	void PostRender(void);

	void SetTentacle(glm::vec2 pos, glm::vec2 pointPos);

	void FlipTentacle();

	float GetLength() const { return length; }

	glm::vec2 GetPointPosition() const { return pointPosition; }

	void SetIsEnd(bool isEnd) { this->isEnd = isEnd; }
	bool GetIsEnd() const { return isEnd; }

	void SetEndRenderSize(float size) { endRenderSize = size; }

	TentacleLink(glm::vec2 position, float length = 1.f, float rotation = 0.f);

	void SetAttached(bool attached) { isAttached = attached;}

private:
	float length = 1.f;

	float rotation = 0.f;

	glm::vec2 pointPosition;

	unsigned int baseTentacleSprite;
	unsigned int endTentacleSprite;
	unsigned int attachedEndSprite;

	bool isEnd = false;
	bool isAttached = false;

	float endRenderSize = 2.f;

	float redTimer = 0.f;

	const float width = 8.f;
};