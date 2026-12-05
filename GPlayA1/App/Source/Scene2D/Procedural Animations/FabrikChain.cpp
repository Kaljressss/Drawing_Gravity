#include "FabrikChain.h"

void FabrikChain::ResolveCollisions(std::vector<FabrikNode*>& nodes)
{

	enum CollisionSide {
		UP,
		DOWN,
		LEFT,
		RIGHT,
		NONE
	};
		
	CollisionSide side = NONE;

	glm::vec2 prevShift = glm::vec2(0.f);
	glm::vec2 endShift = glm::vec2(0.f);


	bool isFirst = true;
	for (FabrikNode* node : nodes) {
		node->MoveBase(endShift);

		for (glm::vec2 obstacle : obstaclePos) {
			side = NONE;

			float minX = obstacle.x - obstacleHalfSize.x;
			float maxX = obstacle.x + obstacleHalfSize.x;

			float minY = obstacle.y - obstacleHalfSize.y;
			float maxY = obstacle.y + obstacleHalfSize.y;

			glm::vec2 base = node->GetBase();
			glm::vec2 end = node->GetEnd();

			bool baseIn = false;
			bool endIn = false;

			if (base.x < minX || base.x > maxX || base.y < minY || base.y > maxY) {
				if (end.x < minX || end.x > maxX || end.y < minY || end.y > maxY) {
					continue;
				}
				else if (side == NONE) {
					if (base.x < minX && end.x >= minX) { side = LEFT; }
					if (base.x > maxX && end.x <= maxX) { side = RIGHT; }
					if (base.y < minY && end.y >= minY) { side = DOWN; }
					if (base.y > maxY && end.y <= maxY) { side = UP; }
					endIn = true;
				}
				if (side == NONE) prevShift = glm::vec2(0.f);
			}

			else {
				baseIn = true;
			}

			if (end.x > minX && end.x < maxX && end.y > minY && end.y < maxY) {
				endIn = true;
			}


			if (baseIn || endIn) {

				//float yDist = obstacleHalfSize.y - glm::length(obstacle.y - base.y);
				enum Edge {
					BASE,
					END
				};
				struct EdgeSelected {
					Edge edge = BASE;
					glm::vec2 edgePos;
				};

				std::vector<EdgeSelected> edgePos;
				if (baseIn) {
					EdgeSelected edge;
					edge.edge = BASE;
					edge.edgePos = node->GetBase();
					edgePos.push_back(edge);
				}
				if (endIn) {
					EdgeSelected edge;
					edge.edge = END;
					edge.edgePos = node->GetEnd();
					edgePos.push_back(edge);
				}
				for (int i = 0; i < edgePos.size(); i++) {
					glm::vec2 currEdge = edgePos[i].edgePos;
					float margin = 0.1f;
					if (side == LEFT) {
						float xDist = glm::length(minX - currEdge.x);
						prevShift = glm::vec2{ -xDist - margin, 0.f };
					}

					else if (side == RIGHT) {
						float xDist = glm::length(maxX - currEdge.x);
						prevShift = glm::vec2{ xDist + margin, 0.f };
					}

					else if (side == UP) {
						float yDist = glm::length(maxY - currEdge.y);
						prevShift = glm::vec2{ 0.f, yDist + margin };
					}
					else if (side == DOWN) {
						float yDist = glm::length(minY - currEdge.y);
						prevShift = glm::vec2{ 0.f, -yDist - margin };

					}
					if (edgePos[i].edge == BASE)
						node->MoveBase(prevShift);
					if (edgePos[i].edge == END) {
						node->MoveEnd(prevShift);
						endShift = prevShift;
					}
				}
				
			}

			/*glm::vec2 closestIntercept;

			if (glm::length(xIntercept - node->GetBase()) < glm::length(yIntercept - node->GetBase())) {
				closestIntercept = xIntercept;
			}
			else {
				closestIntercept = yIntercept;
			}*/

			//glm::vec2 dir = glm::normalize(node->GetBase() - obstacle);
			//prevShift = dir * (obstacleHalfSize.x - glm::length(obstacle - node->GetBase()));
			////float rah =	glm::length(obstacle - node->GetBase());
			//node->MoveBase(prevShift);
		}
	}
}

void FabrikChain::SetChain(glm::vec2 end, bool front, bool obstacleConstraints)
{
	//front = false;
	if (nodes.empty())
		return;



	float dist;

	glm::vec2 nodeBase = end;

	if (!front) {
		glm::vec2 startPos = vec2Position;

		FabrikNode* currNode;

		if (obstacleConstraints)
			ResolveCollisions(nodes);

		for (size_t i = 0; i < nodes.size(); ++i)
		{
			//if (front)
			//	currLink = links[i];
			//else
			currNode = nodes[nodes.size() - 1 - i];
			if (glm::length(nodeBase - currNode->GetBase()) > 1e-8f) {
				currNode->SetNode(nodeBase, currNode->GetBase());
			}
			nodeBase = currNode->GetEnd();


		}

		if (obstacleConstraints)
			ResolveCollisions(nodes);

		nodeBase = startPos;

		for (size_t i = 0; i < nodes.size(); ++i)
		{
			//if (front)
			//	currLink = links[i];
			//else
			currNode = nodes[i];
			currNode->SetNode(nodeBase, currNode->GetBase());
			nodeBase = currNode->GetEnd();
		}
		if (obstacleConstraints)
			ResolveCollisions(nodes);
	}
	else {
		glm::vec2 startPos = nodes[nodes.size() - 1]->GetBase();
		FabrikNode* currNode;
		for (size_t i = 0; i < nodes.size(); ++i)
		{
			//if (front)
			//	currLink = links[i];
			//else
			currNode = nodes[i];
			currNode->SetNode(nodeBase, currNode->GetEnd());
			nodeBase = currNode->GetEnd();
		}
		if (obstacleConstraints)
			ResolveCollisions(nodes);
	}
}



void FabrikChain::AddForce(Type type, glm::vec2 force, const double dt, std::string forceName)
{
	NodeForce newForce;
	newForce.forceName = forceName;
	//if (type == FRONT) {
	//	newForce.nodes.push_back(nodes.front());
	//}
	//else if (type == BACK) {
	//	newForce.nodes.push_back(nodes.back());
	//}
	//else if (type == WHOLE) {
	//	for (FabrikNode* node : nodes) {
	//		newForce.nodes.push_back(node);
	//		newForce.type = WHOLE;
	//	}
	//}
	for (FabrikNode* node : nodes) {
		newForce.nodes.push_back(node);
		newForce.type = type;
	}
	newForce.force = force * static_cast<float>(dt);

	forces.push_back(newForce);
}

void FabrikChain::AddForce(std::vector<FabrikNode*> nodes, glm::vec2 force, const double dt, std::string forceName)
{
	NodeForce newForce;
	newForce.nodes = nodes;
	newForce.forceName = forceName;
	std::cout << dt << '\n';
	newForce.force = force * static_cast<float>(dt);
	newForce.type = SELECTED;
}

void FabrikChain::ResolveForces(bool collisions)
{
	for (NodeForce force : forces) {
		if (force.type == FRONT) {
			for (FabrikNode* node : nodes) {
				int centerIndex = 0;


				for (int i = 0; i < nodes.size(); ++i) {
					float indexDiff = fabs(centerIndex - fabs(i - centerIndex));
					float appliedForce = glm::length(force.force);
					appliedForce /= std::pow(2, indexDiff);


					nodes[i]->MoveBase(force.force * appliedForce);
				}
			}
		}
		else if (force.type == BACK) {
			int centerIndex = nodes.size() - 1;


			for (int i = 0; i < nodes.size(); ++i) {
				float indexDiff = fabs(centerIndex - fabs(i - centerIndex));
				float appliedForce = glm::length(force.force);
				appliedForce /= std::pow(2, indexDiff);


				nodes[i]->MoveBase(force.force * appliedForce);
			}
		}
		else if (force.type == WHOLE) {
			int centerIndex = (nodes.size() - 1) / 2;


			for (int i = 0; i < nodes.size(); ++i) {
				float indexDiff = fabs(centerIndex - fabs(i - centerIndex));
				float appliedForce = glm::length(force.force);
				appliedForce /= std::pow(2, indexDiff);


				nodes[i]->MoveBase(force.force * appliedForce);
			}
		}
	}
}
