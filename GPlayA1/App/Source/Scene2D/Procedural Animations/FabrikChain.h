#pragma once

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include "FabrikNode.h"
#include <vector>

#include "../Library/Source/Primitives/Entity2D.h"

#include "../App/Source/Scene2D/Map2D.h"

class FabrikChain : public CEntity2D{
private:
	CMap2D* map;
public:

	enum Type {
		FRONT,
		BACK,
		WHOLE,
		SELECTED
	};

	struct NodeForce {
		glm::vec2 force = glm::vec2(0.f);
		std::vector<FabrikNode*> nodes;
		std::string forceName = "";
		Type type = SELECTED;
	};

	void SetMap(CMap2D* map) { this->map = map; };

	void SetChain(glm::vec2 end, bool front = false, bool obstacleConstraints = false);

	void AddForce(Type type, glm::vec2 force, const double dt = 1, std::string forceName = "");
	void AddForce(std::vector<FabrikNode*> nodes, glm::vec2 force, const double dt = 1, std::string forceName = "");

	void ResolveForces(bool collisions = false);

	glm::vec2 GetEnd() { return nodes[nodes.size() - 1]->vec2Position; };

	void InitObstacles(std::vector<glm::vec2> positions, glm::vec2 halfSize) { obstaclePos = positions; obstacleHalfSize = halfSize; };
	//// Init
	//virtual bool Init(void) {};

	//// Reset
	//virtual bool Reset(void);

	//// Update
	//virtual bool Update(const double dElapsedTime);

	//// PreRender
	//virtual void PreRender(void);

	//// Render
	//virtual void Render(void);

	//// PostRender
	//virtual void PostRender(void);

protected:
	std::vector<FabrikNode*> nodes;

	std::vector<glm::vec2> obstaclePos;

	glm::vec2 obstacleHalfSize;

	void ResolveCollisions(std::vector<FabrikNode*>& nodes);

	std::vector<NodeForce> forces;

};