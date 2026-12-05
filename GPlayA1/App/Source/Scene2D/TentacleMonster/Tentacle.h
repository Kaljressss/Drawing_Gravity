#pragma once

#include <vector>
#include "../App/Source/Scene2D/NeuralNetwork/Math.h"
#include "TentacleLink.h"

class Tentacle {
public:
	float GetTotalLength() const;

	bool SetTentacle(glm::vec2 pointPos, bool front = false);

	Tentacle(const float length, const int linkAmt, glm::vec2 startPos);

	void PreRender();
	void Render();
	void PostRender();

	bool Init();

	void SetTarget(glm::vec2 target) { moveTarget = target; anchored = false;
	}

	void Update(const double dElapsedTime);

	glm::vec2 GetForce();

	glm::vec2 GetTarget() { return moveTarget; };

	glm::vec2 GetEnd() { return links.back()->vec2Position; };

	bool GetIsAnchored() { return anchored; };

	static glm::vec2 CalculatePotentialForce(const glm::vec2& point, const glm::vec2& target);

	~Tentacle() {
		for (TentacleLink* link : links) {
			delete link;
		}
	}

	float GetAnchoredTimer() const { return anchoredTimer; }

	void SetTargetDist(float dist) { this->dist = dist;
	distTimer = Math::Sigmoid((avgDistTimer) - (dist)) / 2.f;
	}

private:
	float dist = 0.f;

	float distTimer = 0.f;

	const float avgDistTimer = 200.f; //1 sec anchor time for each dist

	float CalcTotalLength();

	bool anchored;

	float totalLength = 0.f;

	float anchoredTimer = 0.f;

	const float moveSpeed = 700.f;

	std::vector<TentacleLink*> links;

	glm::vec2 moveTarget;

	const int numEnds = 6;
	const int endSpread = 5;

	const float endRenderStartSize = 3.f;
	const float endRenderEndSize = 1.f;

	static constexpr float defaultDist = 40.f;
};