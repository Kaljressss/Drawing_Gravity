#include "PlayerBody.h"
#include <cmath>

PlayerBody::PlayerBody(glm::vec2 startPos, int numNodes, float length, float startSize, float endSize)
{
	float size = startSize;
	float nodeLength = length / numNodes;
	vec2Position = startPos;
	float sizeGrad = (endSize - startSize) / numNodes;
	glm::vec2 nodePos = vec2Position;
	for (int i = 0; i < numNodes; ++i) {
		nodes.push_back(new PlayerSegment(nodePos, size, nodeLength));
		size += sizeGrad;
		nodePos = nodes[i]->GetEnd();
		nodes[i]->SetShader("Shader2D");
	}
	targetPos = vec2Position;

	map = CMap2D::GetInstance();
	FabrikChain::SetMap(map);



}

bool PlayerBody::Init(void) {
	return true;
}

bool PlayerBody::Update(const double dElapsedTime) {

//	std::cout << vec2Position.x << ' ' << vec2Position.y << '\n';

	ResolveForces(true);

	//glm::vec2 currEndPos = nodes.back()->GetEnd();

	//glm::vec2 movement = (targetPos - vec2Position);
	//movement *= dElapsedTime * bodyMoveSpd;

	//currEndPos += movement;

	SetChain(nodes[nodes.size() - 1]->GetEnd(), false, true);
	
	forces.clear();

	return true;
}

void PlayerBody::PreRender() {
	for (FabrikNode* node : nodes) {
		node->PreRender();
	}
}

void PlayerBody::Render() {
	for (FabrikNode* node : nodes) {
		node->Render();
	}
}

void PlayerBody::PostRender() {
	for (FabrikNode* node : nodes) {
		node->PostRender();
	}
}
