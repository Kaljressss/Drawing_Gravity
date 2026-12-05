#pragma once

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include "Primitives/Entity2D.h"


class IKLink : public CEntity2D {
protected:
	float length;

	glm::vec2 endPos = glm::vec2(0.f);
	glm::vec2 dir = glm::vec2(0.f);

public:
	void SetLink(glm::vec2 startPos, glm::vec2 targetPos);
	void SetLength(float length) { this->length = length; };

	float GetLength() { return length; };

	glm::vec2 GetEnd() { return endPos; };

};