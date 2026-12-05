#include "Chain.h"

Chain::Chain(glm::vec2 location, int amtLinks, float chainSize)
{
	float linkLen = chainSize / amtLinks;

	vec2Position = location;

	float size = 100.f;
//	float nodeLength = length / numNodes;
//	vec2Position = startPos;
	//float sizeGrad = (endSize - startSize) / numNodes;
	glm::vec2 nodePos = vec2Position;
	float linkLength = chainSize / amtLinks;

	for (int i = 0; i < amtLinks; ++i) {
		nodes.push_back(new ChainLink(nodePos, size, linkLength));
		//size += sizeGrad;
		nodePos = nodes[i]->GetEnd();
		nodes[i]->SetShader("Shader2D");
	}
//	targetPos = vec2Position;

	//map = ;
	FabrikChain::SetMap(CMap2D::GetInstance());
}


bool Chain::Init(void) {
	return true;
}

bool Chain::Update(const double dElapsedTime) {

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

void Chain::PreRender() {
	for (FabrikNode* node : nodes) {
		node->PreRender();
	}
}

void Chain::Render() {
	for (FabrikNode* node : nodes) {
		node->Render();
	}
}

void Chain::PostRender() {
	for (FabrikNode* node : nodes) {
		node->PostRender();
	}
}
