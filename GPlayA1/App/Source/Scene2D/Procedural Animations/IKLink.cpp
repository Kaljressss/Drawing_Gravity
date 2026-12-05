#include "IKLink.h"

void IKLink::SetLink(glm::vec2 startPos, glm::vec2 targetPos)
{
	dir = glm::normalize(targetPos - startPos);
	vec2Position = startPos;
	endPos = dir * length + vec2Position;
}
