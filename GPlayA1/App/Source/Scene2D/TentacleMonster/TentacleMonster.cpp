#include "TentacleMonster.h"

bool TentacleMonster::Init(void)
{
	map2D = CMap2D::GetInstance();
	// Find the indices for the player in arrMapInfo, and assign it to pPlayer2D
	unsigned int uiRow = -1;
	unsigned int uiCol = -1;
	if (map2D->FindValue(400, uiRow, uiCol) == false)
		return false;

	map2D->SetMapInfo(uiRow, uiCol, 0);

	vec2Position = glm::vec2(uiCol * map2D->GetTileSize().x + map2D->GetTileHalfSize().x, uiRow * map2D->GetTileSize().y + map2D->GetTileHalfSize().y);
	targetPos = vec2Position;
	forcePos = vec2Position;

	map2D->GetObstaclePos(std::vector<int>{100});

	//vec2Position = glm::vec2(0.f);

	mouseController = CMouseController::GetInstance();
	keyboardController = CKeyboardController::GetInstance();

	pathfinder.SetMap(map2D);
	pathfinder.SetPos(vec2Position);

	for (int i = 0; i < numTentacles; i++)
	{
		tentacles.push_back(new Tentacle(linkLength * 1.2f, numLinks, vec2Position));
	}
	for (Tentacle* tentacle : tentacles) {
		tentacle->Init();
		tentacle->SetTentacle(vec2Position);
		tentacle->SetTarget(vec2Position);
	}

	projection = glm::ortho(0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowWidth", 800.0f),
		0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f),
		-1.0f, 1.0f);

	// Generate the VAO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	iTextureID = CImageLoader::GetInstance()->LoadTextureGetID("Image/tent_monster.png", true);


	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);

	raycastAmt = 180;
	std::cout << raycastAmt << '\n';
	SetRaycastDegree(raycastAmt);

	return true;
}

bool TentacleMonster::Update(const double dElapsedTime)
{
	//std::cout << "Rahh \n";
	//glm::vec2 mousePos = glm::vec2(mouseController->GetMousePositionX(), CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f) - mouseController->GetMousePositionY());

	//targetPos = mousePos;
	//std::cout << "Movespeed" << moveSpeed << '\n';

	glm::vec2 gravityForce = gravity * glm::vec2(0.f, 1.f) * (float)dElapsedTime;
	forcePos -= gravityForce;

	pathfinder.SetPos(vec2Position);

	if (glm::length(playerPos - vec2Position) > 40.f) {
		pathfinder.SetPath(playerPos);

	}

	targetPos = pathfinder.GetPos();


	for (Tentacle* tentacle : tentacles) {
		tentacle->SetTargetDist(glm::length(targetPos - vec2Position));
	}


	struct PotentialForce
	{
		glm::vec2 intersectionPt;
		Tentacle* tentacle;
		float magnitude;
	};



	std::vector<PotentialForce> potentialForces;


	glm::vec2 targetRange;
	{
		glm::vec2 dir = glm::normalize(targetPos - vec2Position);
		const float moveDist = 200.f;
		targetRange = dir * moveDist + vec2Position;
	}

	glm::vec2 totalPotForce = vec2Position + gravityForce;

	//for (Tentacle* tentacle : tentacles) {
	//	totalPotForce += Tentacle::CalculatePotentialForce(vec2Position, tentacle->GetTarget());
	//}
	totalPotForce = forcePos;

	//std::cout << totalPotForce.x << ' ' << totalPotForce.y << '\n';
	//std::cout << vec2Position.x << ' ' << vec2Position.y << '\n';

	if (movementCdTimer < 1e-8f) {
		for (int i = 0; i < raycastAmt; i++)
		{
			glm::vec2 dir = glm::normalize(glm::vec2(cos(glm::radians(raycastDegree * i)), sin(glm::radians(raycastDegree * i))));
			glm::vec2 intersectionPt;
			if (Raycast(dir, intersectionPt))
			{



				Tentacle* bestTentacle = nullptr;
				float bestMagnitude = 0.f;

				bool samePos = false;

				Tentacle* samePosTentacle = nullptr;

				for (Tentacle* tentacle : tentacles) {


					if (glm::length(tentacle->GetTarget() - intersectionPt) < 30.f) {
						samePos = true;
						samePosTentacle = tentacle;
						break;
					}
				}


				for (Tentacle* tentacle : tentacles)
				{
					//bool returning = false;
					////for (PotentialForce& force : potentialForces) {
					////	if (force.tentacle == tentacle) {
					////		returning = true;
					////		break;
					////	}
					////}
					//if (returning)
					//	continue;

					if (tentacle->GetAnchoredTimer() > 1e-8f) {
						continue;
					}

					if (samePos && tentacle != samePosTentacle)
						continue;

					glm::vec2 potForce = Tentacle::CalculatePotentialForce(vec2Position, intersectionPt);
					float forceMagnitude = glm::length(totalPotForce - Tentacle::CalculatePotentialForce(vec2Position, tentacle->GetTarget()) + Tentacle::CalculatePotentialForce(vec2Position, intersectionPt) - targetRange);
					//std::cout << "Magnitude:" << forceMagnitude << '\n';
				//	std::cout << Tentacle::CalculatePotentialForce(vec2Position, intersectionPt).x << ' ' << Tentacle::CalculatePotentialForce(vec2Position, intersectionPt).y << '\n';
					//std::cout << "CurrForce:" << glm::length(targetPos - forcePos) << '\n';
					if (bestTentacle == nullptr || glm::length(tentacle->GetTarget() - vec2Position) > linkLength || (forceMagnitude < glm::length(totalPotForce - Tentacle::CalculatePotentialForce(vec2Position, bestTentacle->GetTarget()) + Tentacle::CalculatePotentialForce(vec2Position, intersectionPt) - targetRange) && forceMagnitude < glm::length(targetRange - totalPotForce))) {
						bestTentacle = tentacle;
						bestMagnitude = forceMagnitude;
					}

				}

				PotentialForce force;
				force.intersectionPt = intersectionPt;
				force.tentacle = bestTentacle;
				force.magnitude = bestMagnitude;
				potentialForces.push_back(force);
			}


			PotentialForce bestForce{ glm::vec2(0.f), nullptr, 0.f };
			for (const PotentialForce& force : potentialForces)
			{
				if (bestForce.tentacle == nullptr || (fabs(force.magnitude) < fabs(bestForce.magnitude)))
				{

					bestForce = force;
				}
			}
			if (bestForce.tentacle != nullptr && glm::length(bestForce.intersectionPt - vec2Position) < linkLength) {
				bestForce.tentacle->SetTarget(bestForce.intersectionPt);
				movementCdTimer = movementCd;
				if (glm::length(bestForce.intersectionPt - glm::vec2(0.f)) < 1e-8f) {
					std::cout << "point is 0" << '\n';
				}
			}
		}
	}
	else {
		movementCdTimer -= (float)dElapsedTime;
	}


	glm::vec2 totalForce = glm::vec2(0.f);
	//glm::vec2 totalForce = glm::vec2(0.f);
	for (Tentacle* tentacle : tentacles)
	{
		tentacle->SetTentacle(vec2Position, true); // set base pos
		tentacle->Update(dElapsedTime);

		totalForce += tentacle->GetForce();
	}


	totalForce *= moveSpeed;

	float collision = 0.f;

	bool hasAnchored = false;

	//for (Tentacle* tentacle : tentacles) {
	//	if (tentacle->GetIsAnchored()) {
	//		hasAnchored = true;
	//		break;
	//	}
	//}
	glm::vec2 movement = glm::vec2(0.f);
	//if (map2D->GetInstance()->CheckHorizontalCollision(vec2Position, map2D->GetTileHalfSize(), vec2Position + totalForce, collision) == CSettings::NEGATIVE && map2D->GetInstance()->CheckVerticalCollision(vec2Position, map2D->GetTileHalfSize(), vec2Position + totalForce, collision) == CSettings::NEGATIVE)
	if (glm::length(totalForce) > 1e-8f) {

		movement = totalForce;
	}
	//movement = totalForce;
	//gravityForce += dElapsedTime;

	if (glm::length(movement) < 1e-8f)
	{
		movement = momentumPos - vec2Position;
	}
	else {
		momentumPos = movement + vec2Position;
	}

	movement -= gravityForce;
	float collCoord;

	forcePos = movement + vec2Position;

	{
		bool isAnchored = false;
		for (Tentacle* tentacle : tentacles) {
			if (tentacle->GetIsAnchored()) {
				isAnchored = true;
			}
		}
		if (isAnchored) {
			glm::vec2 bodyDir = glm::normalize(targetPos - vec2Position);
			bodyDir *= bodyMoveSpeed;

			movement += bodyDir;
		}
	}
	

	movement *= dElapsedTime;

	

	if (map2D->CheckHorizontalCollision(vec2Position, map2D->GetTileHalfSize(), vec2Position + movement, collCoord))
	{
		movement.x = 0.f;
		velocity.x = 0.f;
	}
	if (map2D->CheckVerticalCollision(vec2Position, map2D->GetTileHalfSize(), vec2Position + movement, collCoord))
	{
		movement.y = 0.f;
		velocity.y = 0.f;
	}
	
	//velocity += movement;

	vec2Position += movement;

	return true;
}

void TentacleMonster::PreRender(void)
{
	for (Tentacle* tentacle : tentacles)
	{
		tentacle->PreRender();
		tentacle->Render();
		tentacle->PostRender();
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Activate the shader
	CShaderManager::GetInstance()->Use(sShaderName);
}

void TentacleMonster::Render(void)
{

	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(vec2Position, 0.0f));
	model = glm::rotate(model, 0.f, glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(300.f, 300.0f, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();

}

void TentacleMonster::PostRender(void)
{
	glDisable(GL_BLEND);
}

void TentacleMonster::SetRaycastDegree(const int raycastAmt)
{
	raycastDegree += 360.f / raycastAmt;
	if (raycastDegree >= 360.f)
		raycastDegree -= 360.f;
}

bool TentacleMonster::Raycast(glm::vec2 dir, glm::vec2& intersection)
{
	glm::vec2 intersectPoint = glm::vec2(0.f);
	
	float length = 0.f;
	bool selected = false;
	std::vector<glm::vec2> obstacles = map2D->ReturnObstaclePos();

	glm::vec2 raycastPoint = vec2Position;
	raycastPoint.y += 5.f;

	for (glm::vec2 obstacle : obstacles)
	{
		glm::vec2 hitpt;
		if ((glm::length(obstacle - vec2Position) <= linkLength - map2D->GetTileHalfSize().x && CheckIntercept(dir, raycastPoint, obstacle, map2D->GetTileHalfSize(), hitpt)))
			if (!selected || glm::length(hitpt - raycastPoint) < length) {
				intersectPoint = hitpt;
				selected = true;
				length = glm::length(intersectPoint - raycastPoint);
			}
		{

			//std::cout << "Intersect at: " << intersectPoint.x << ", " << intersectPoint.y << std::endl;
		}
	}
	intersection = intersectPoint;
	return selected;
}
bool TentacleMonster::CheckIntercept(glm::vec2 dir, glm::vec2 origin, glm::vec2 target, glm::vec2 halfSize, glm::vec2& intersectPoint)
{
	float yGrad = dir.y / dir.x;
	float xGrad = dir.x / dir.y;
	
	float minX = target.x - halfSize.x;
	float maxX = target.x + halfSize.x;

	float minY = target.y - halfSize.y;
	float maxY = target.y + halfSize.y;

	float intersectY = (dir.y > 0) ? minY : maxY;
	float intersectX = (dir.x > 0) ? minX : maxX;

	if (fabs(dir.x) > 1e-8f)
	{
		float t = (intersectX - origin.x) / dir.x; //check if facing  obstacle is in front;
		if (t > 1e-8f)
		{
			float hitY = origin.y + yGrad * (intersectX - origin.x);
			if (hitY >= minY && hitY <= maxY)
			{
				intersectPoint = glm::vec2(intersectX, hitY);
				return true;
			}
		}
	}

	if (fabs(dir.y) > 1e-8f)
	{
		float t = (intersectY - origin.y) / dir.y;
		if (t > 1e-8f)
		{
			float hitX = origin.x + xGrad * (intersectY - origin.y);
			if (hitX >= minX && hitX <= maxX)
			{
				intersectPoint = glm::vec2(hitX, intersectY);
				return true;
			}
		}
	}

	return false;
}
