#include "PlayerLimb.h"

PlayerLimb::PlayerLimb(float bone0Length, float bone1Length, glm::vec2 startPos)
{
	PlayerBone* bone0 = new PlayerBone(bone0Length, startPos);
	PlayerBone* bone1 = new PlayerBone(bone1Length, startPos);

	links.push_back(bone0);
	links.push_back(bone1);

	vec2Position = startPos;
	targetPos = startPos;
	currEnd = targetPos;
	SetShader("Shader2D");
	bone0->SetShader("Shader2D");
	bone1->SetShader("Shader2D");
}

void PlayerLimb::PreRender() {
	for (IKLink* link : links)
		link->PreRender();
}

void PlayerLimb::Render() {
	for (IKLink* link : links)
		link->Render();
}

void PlayerLimb::PostRender() {
	for (IKLink* link : links)
		link->PostRender();
}

bool PlayerLimb::Update(const double dt) {
	IKChain::SetChain(currLink);
	return true;
}