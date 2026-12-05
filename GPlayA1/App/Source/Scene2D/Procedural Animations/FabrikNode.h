#pragma once

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include "Primitives/Entity2D.h"




class FabrikNode : public CEntity2D {


protected:
	glm::vec2 dir;
	glm::vec2 endPos;

	float length;

	FabrikNode* nextNode = nullptr;
	FabrikNode* prevNode = nullptr;

public:
	void SetNode(glm::vec2 basePos, glm::vec2 endPos);

	glm::vec2 GetBase() {
		return vec2Position;
	};
	glm::vec2 GetEnd() {
		return endPos;
	};

	float GetLength() {
		return length;
	}

	void SetBase(glm::vec2 base) {
		vec2Position = base;
	}
	void SetEnd(glm::vec2 end) {
		endPos = end;
	}



	void MoveBase(glm::vec2 movement) { vec2Position += movement; MoveEnd(movement); };
	void MoveEnd(glm::vec2 movement) { endPos += movement; };
};