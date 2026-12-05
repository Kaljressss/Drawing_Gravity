#include "Tentacle.h"

float Tentacle::GetTotalLength() const
{
	return totalLength;
}

bool Tentacle::SetTentacle(glm::vec2 pointPos, bool front)
{
	//front = false;
	if (links.empty())
		return false;

	

	float dist;
	
	glm::vec2 linkBase = pointPos;
	
	if (!front) {
		glm::vec2 startPos = links[0]->vec2Position;

		TentacleLink* currLink;

		for (size_t i = 0; i < links.size(); ++i)
		{
			//if (front)
			//	currLink = links[i];
			//else
			currLink = links[links.size() - 1 - i];
			if (glm::length(linkBase - currLink->vec2Position) > 1e-8f) {
				currLink->SetTentacle(linkBase, currLink->vec2Position);
			}
			linkBase = currLink->GetPointPosition();
			

		}

		linkBase = startPos;

		for (size_t i = 0; i < links.size(); ++i)
		{
			//if (front)
			//	currLink = links[i];
			//else
			currLink = links[i];
			currLink->SetTentacle(linkBase, currLink->vec2Position);
			linkBase = currLink->GetPointPosition();
		}
	}
	else {
		glm::vec2 startPos = links[links.size() - 1]->vec2Position;
		TentacleLink* currLink;
		for (size_t i = 0; i < links.size(); ++i)
		{
			//if (front)
			//	currLink = links[i];
			//else
			currLink = links[i];
			currLink->SetTentacle(linkBase, currLink->GetPointPosition());
			linkBase = currLink->GetPointPosition();
		}
	}
		
}

void Tentacle::Update(const double dElapsedTime)
{
	if (dElapsedTime < 1e-8f)
		return;

	if (glm::length(links.back()->vec2Position - moveTarget) < links.back()->GetLength() * 2.f) {
		if (!anchored) {
			anchoredTimer = distTimer;
		}
		anchored = true;
	}
	else {
		anchored = false;
		//std::cout << "Unanchored \n";
	}

	if (glm::length(moveTarget - links.front()->vec2Position) > totalLength + 1e-8f) {
		moveTarget = links.front()->vec2Position;
	}

	if (!anchored) {

		glm::vec2 currEnd = links.back()->vec2Position;
		glm::vec2 dir = glm::normalize(moveTarget - currEnd);
		dir *= moveSpeed * (float)dElapsedTime;
		this->SetTentacle(currEnd + dir);

		//std::cout << glm::length(moveTarget - currEnd) << '\n';
	}
	else {
		anchoredTimer -= (float)dElapsedTime;
	}

	//for (TentacleLink* link : links)
	//{
	//	link->Update(dElapsedTime);
	//	link->SetAttached(anchored);
	//}
}

glm::vec2 Tentacle::GetForce()
{
	if (!anchored) {
		return glm::vec2(0.f);
	}

	float dist = glm::length(links.back()->vec2Position - links.front()->vec2Position);
	float forceAmt = dist - defaultDist;
	glm::vec2 dir = glm::normalize(links.back()->vec2Position - links.front()->vec2Position);
	return dir * forceAmt;
}

glm::vec2 Tentacle::CalculatePotentialForce(const glm::vec2& point, const glm::vec2& target)
{
	if (glm::length(point - target) < 1e-8f)
		return glm::vec2(0.f);
	glm::vec2 dir = glm::normalize(target - point);
	float forceAmt = glm::length(point - target) - defaultDist;
	return dir * forceAmt;
}

Tentacle::Tentacle(float length, int linkAmt, glm::vec2 startPos)
{
	float linkLength = length / linkAmt;
	for (int i = 0; i < linkAmt; ++i)
	{
		//if (i > 0)
		//	startPos = links[i - 1]->Get();

		links.push_back(new TentacleLink(startPos, linkLength));
	}

	CalcTotalLength();
}

float Tentacle::CalcTotalLength()
{
	totalLength = 0.f;
	for (TentacleLink* link : links)
	{
		totalLength += link->GetLength();
	}
	return totalLength;
}

void Tentacle::PreRender()
{
	for (TentacleLink* link : links)
	{
		link->PreRender();
	}
}

void Tentacle::Render()
{
	for (TentacleLink* link : links)
	{
		link->Render();
	}

	for (TentacleLink* link : links)
	{
		if (link->GetIsEnd())
			link->RenderEnd();
	}
}

void Tentacle::PostRender()
{
	for (TentacleLink* link : links)
	{
		link->PostRender();
	}
}

bool Tentacle::Init() {

	for (TentacleLink* tentacle : links) {
		tentacle->SetShader("Shader2D");
		tentacle->Init();
	}

	const float endSizeDiff = endRenderStartSize - endRenderEndSize;
	float currSize = endRenderStartSize;
	for (int i = 0; i < numEnds * endSpread; ++i)
	{
		if (i % endSpread == 0) {
			links[links.size() - 1 - i]->SetIsEnd(true);
			links[links.size() - 1 - i]->SetEndRenderSize(currSize);
			currSize -= endSizeDiff / (numEnds - 1);
		}
	}

	return true;
}