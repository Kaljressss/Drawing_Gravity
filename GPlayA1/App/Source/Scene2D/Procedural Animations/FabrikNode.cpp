#include "FabrikNode.h"

void FabrikNode::SetNode(glm::vec2 basePos, glm::vec2 endPos) {
	this->vec2Position
		= basePos;
	if (glm::length(basePos - endPos) > 1e-8f)
		this->dir = glm::normalize(endPos - basePos);
	this->endPos = basePos + dir * length;
}