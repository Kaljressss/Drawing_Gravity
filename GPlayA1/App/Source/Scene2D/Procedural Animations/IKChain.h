#pragma once

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include "Primitives/Entity2D.h"

#include "IKLink.h"

#include <vector>

class IKChain : public CEntity2D {
protected:
	std::vector<IKLink*> links;
public:

	float GetTotalLength() { return links[0]->GetLength() + links[1]->GetLength(); };

	struct PotentialLinks {
		std::vector<IKLink> links;
	};

	std::vector<PotentialLinks> GetPotentialLinks(glm::vec2 endPos);

	glm::vec2 GetEnd() { return links[1]->GetEnd(); };

	void SetChain(glm::vec2 joint, glm::vec2 endPos);

	void SetChain(PotentialLinks links);

};