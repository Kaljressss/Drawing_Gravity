/**
 Player2D
 @brief A class representing the player object
 By: Toh Da Jun
 Date: Mar 2020
 */
#include "Player2D.h"

#include <iostream>
using namespace std;

// Include Shader Manager
#include "RenderControl\ShaderManager.h"

// Include ImageLoader
#include "System\ImageLoader.h"

// Include the MeshBuilder so we can create 2D Quad Mesh for rendering
#include "Primitives/MeshBuilder.h"

// Include Game Manager
#include "GameManager.h"

#include "../App/Source/Scene2D/BreakableObjManager.h"

/**
 @brief Constructor This constructor has protected access modifier as this class will be a Singleton
 */
CPlayer2D::CPlayer2D(void)
	: pMap2D(NULL)
	, pKeyboardController(NULL)
	, pMouseController(NULL)
	, pProjectileManager2D(NULL)
	, pInventoryManager(NULL)
	, pInventoryItem(NULL)
{
	// Initialise position of the player
	vec2Position = glm::vec2(0);
}

/**
 @brief Destructor This destructor has protected access modifier as this class will be a Singleton
 */
CPlayer2D::~CPlayer2D(void)
{
	// We won't delete this since it was created elsewhere
	pInventoryManager = NULL;

	// We won't delete this since it was created elsewhere
	pProjectileManager2D = NULL;

	// We won't delete this since it was created elsewhere
	pMouseController = NULL;

	// We won't delete this since it was created elsewhere
	pKeyboardController = NULL;

	// We won't delete this since it was created elsewhere
	pMap2D = NULL;

	// optional: de-allocate all resources once they've outlived their purpose:
	glDeleteVertexArrays(1, &VAO);
}

/**
  @brief Initialise this instance
  */
bool CPlayer2D::Init(void)
{
	// Store the keyboard controller singleton instance here
	pKeyboardController = CKeyboardController::GetInstance();
	// Reset all keys since we are starting a new game
	pKeyboardController->Reset();
	// Store the mouse controller singleton instance here
	pMouseController = CMouseController::GetInstance();

	// Store the pProjectileManager2D singleton instance here
	//pProjectileManager2D = CProjectileManager2D::GetInstance();
	//if (pProjectileManager2D->Init() == false)
	//{
	//	cout << "Unable to initialise pProjectileManager2D" << endl;
	//	return false;
	//}
	//// Reset the cShootStatus
	//cShootStatus.Reset();

	// Get the handler to the CSettings instance
	pSettings = CSettings::GetInstance();

	// Get the handler to the CMap2D instance
	pMap2D = CMap2D::GetInstance();
	// Find the indices for the player in arrMapInfo, and assign it to pPlayer2D
	unsigned int uiRow = -1;
	unsigned int uiCol = -1;
	if (pMap2D->FindValue(200, uiRow, uiCol) == false)
		return false;	// Unable to find the start position of the player, so quit this game

	// Erase the value of the player in the arrMapInfo
	pMap2D->SetMapInfo(uiRow, uiCol, 0);

	// Set the start position of the Player to iRow and iCol
	vec2Position = glm::vec2(	uiCol * pMap2D->GetTileSize().x + pMap2D->GetTileHalfSize().x, 
								uiRow * pMap2D->GetTileSize().y + pMap2D->GetTileHalfSize().y);
	vec2MovementVelocity = glm::vec2(1, 1);

	// Set up the projection matrix
	projection = glm::ortho(0.0f,
							CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowWidth", 800.0f),
							0.0f,
							CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f),
							-1.0f, 1.0f);

	// Generate the VAO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	waypointTexture = CImageLoader::GetInstance()->LoadTextureGetID("Image/blackhole.png", true);
	wayPointPos = vec2Position;
	// Load the player texture 
	iTextureID = CImageLoader::GetInstance()->LoadTextureGetID("Image/scene2d_player.png", true);
	if (iTextureID == 0)
	{
		cout << "Unable to load Image/scene2d_player.png" << endl;
		return false;
	}
	
	//CS: Create the animated sprite and setup the animation 
	//pAnimatedSprites = CMeshBuilder::GenerateSpriteAnimation(3, 3);// , pSettings->TILE_WIDTH, pSettings->TILE_HEIGHT);
	//pAnimatedSprites->AddAnimation("idle", 0, 2);
	//pAnimatedSprites->AddAnimation("right", 3, 5);
	//pAnimatedSprites->AddAnimation("left", 6, 8);
	////CS: Play the "idle" animation as default
	//pAnimatedSprites->PlayAnimation("idle", -1, 1.0f);

	//CS: Init the colour to white
	vec4ColourTint = glm::vec4(1.0, 1.0, 1.0, 1.0);

	// Set the Physics to fall status by default
	//cPhysics2D.Init();
	//cPhysics2D.SetHorizontalStatus(CPhysics2D::HORIZONTALSTATUS::IDLE);
	//cPhysics2D.SetVerticalStatus(CPhysics2D::VERTICALSTATUS::FALL);

	// Get the handler to the CInventoryManager instance
	pInventoryManager = CInventoryManager::GetInstance();
	// Add a Lives icon as one of the inventory items
	pInventoryItem = pInventoryManager->Add("Lives", "Image/Scene2D_Lives.tga", 3, 0);
	pInventoryItem->vec2Size = glm::vec2(25, 25);

	// Add a Health icon as one of the inventory items
	pInventoryItem = pInventoryManager->Add("Health", "Image/Scene2D_Health.tga", 100, 100);
	pInventoryItem->vec2Size = glm::vec2(25, 25);


	pInventoryItem = pInventoryManager->Add("DrawChances", "Image/paintbrush.png", 2, 2);
	pInventoryItem->vec2Size = glm::vec2(25, 25);

	pInventoryItem = pInventoryManager->Add("Key", "Image/key2.png", 5, 0);

	tail = new PlayerBody(vec2Position, 10, 40.f, 15.f, 5.f);
	torso = new PlayerBody(vec2Position, 7, 20.f, 13.f, 13.f);


	tail->InitObstacles(pMap2D->GetObstaclePos(std::vector<int>{100, 130}), pMap2D->GetTileHalfSize());

	torso->InitObstacles(pMap2D->ReturnObstaclePos(), pMap2D->GetTileHalfSize());

	leftLeg = new PlayerLimb(7.4f, 7.4f, vec2Position);
	rightLeg = new PlayerLimb(7.4f, 7.4f, vec2Position);

	gravityManager = GravityManager::GetInstance();

	checkPointPos = vec2Position;

	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);

	return true;
}

/**
 @brief Reset this instance
 */
bool CPlayer2D::Reset()
{


	tail->InitObstacles(pMap2D->GetObstaclePos(std::vector<int>{100, 130}), pMap2D->GetTileHalfSize());

	torso->InitObstacles(pMap2D->ReturnObstaclePos(), pMap2D->GetTileHalfSize());
	//std::cout << "reset";
	//unsigned int uiRow = -1;
	//unsigned int uiCol = -1;
	//if (pMap2D->FindValue(200, uiRow, uiCol) == false)
	//	return false;	// Unable to find the start position of the player, so quit this game

	//// Erase the value of the player in the arrMapInfo
	//pMap2D->SetMapInfo(uiRow, uiCol, 0);

	//// Set the start position of the Player to iRow and iCol
	//vec2Position = glm::vec2(uiCol * pMap2D->GetTileSize().x + pMap2D->GetTileHalfSize().x,
	//	uiRow * pMap2D->GetTileSize().y + pMap2D->GetTileHalfSize().y);

	////Set it to fall upon entering new level
	//cPhysics2D.SetHorizontalStatus(CPhysics2D::HORIZONTALSTATUS::IDLE);
	//cPhysics2D.SetVerticalStatus(CPhysics2D::VERTICALSTATUS::FALL);

	////CS: Play the "idle" animation as default
	//pAnimatedSprites->PlayAnimation("idle", -1, 1.0f);

	////CS: Init the colour to white
	//vec4ColourTint = glm::vec4(1.0, 1.0, 1.0, 1.0);

	return true;
}

/**
 @brief Update this instance
 @param dElapsedTime A const double variable contains the time since the last frame
 @return A bool variable to indicate this method successfully completed its tasks
 */
bool CPlayer2D::Update(const double dElapsedTime)
{

//	tail->AddForce(FabrikChain::BACK, tail->GetEnd() - vec2Position, dElapsedTime);

	//tail->SetTarget(glm::vec2(vec2Position.x + 20.f , vec2Position.y));
	
	glm::vec2 movement = glm::vec2(0.f);

	glm::vec2 totalForce = glm::vec2(0.f);
	gravity = gravityManager->GetGravity();
	totalForce += gravity;

	float gravityYDir = 0.f;
	if (abs(gravity.y) > 1e-8f)
		gravityYDir = gravity.y / abs(gravity.y);
	float gravityXDir = 0.f;
	if (abs(gravity.x) > 1e-8f)
		gravityXDir = gravity.x / abs(gravity.x);

	bool moving = false;

	legForceMult = 2.f;

	if (pKeyboardController->IsKeyDown(GLFW_KEY_A)) {
		movement.x -= 100.f;
	}
	if (pKeyboardController->IsKeyDown(GLFW_KEY_D)) {
		movement.x += 100.f;
	}

	if (pKeyboardController->IsKeyDown(GLFW_KEY_W)) {
		movement.y += 100.f;
	}
	if (pKeyboardController->IsKeyDown(GLFW_KEY_S)) {
		movement.y -= 100.f;
	}
	if (pKeyboardController->IsKeyDown(GLFW_KEY_SPACE)) {
		legForceMult = 10.f;
	//	totalForce.y += 100.f;
	}
	if (pKeyboardController->IsKeyDown(GLFW_KEY_Z)) {
		wayPointPos = vec2Position;
	}
	if (pKeyboardController->IsKeyDown(GLFW_KEY_X)) {
		TpPlayer(wayPointPos, gravityXDir, gravityYDir);
	}

	if (pKeyboardController->IsKeyDown(GLFW_KEY_G))
	{
		//vec2Position = checkPointPos;
		PlayerRespawn();

	}


	//tail->AddForce(FabrikChain::FRONT, movement, dElapsedTime);

	//glm::vec2 gravityForce = gravity * static_cast<float>(dElapsedTime);
	bool onFloor = false;



	if (!tpThisFrame) {
		{
			leftLeg->vec2Position = glm::vec2(vec2Position.x - (2.5f * abs(gravityYDir)), vec2Position.y - (2.5f * abs(gravityXDir)));
			glm::vec2 leftLegEndPos;
			if (abs(gravity.y) > 1e-8f)
				leftLegEndPos = glm::vec2(vec2Position.x - 5.f, vec2Position.y + (gravityYDir * 20.f));
			else {
				leftLegEndPos = glm::vec2(vec2Position.x + (gravityXDir * 20.f), vec2Position.y - 5.f);
			}
			glm::vec2 leftLegColl = leftLegEndPos;
			pMap2D->CheckVerticalCollision(vec2Position, glm::vec2(0.f), leftLegEndPos, leftLegColl.y);
			pMap2D->CheckHorizontalCollision(vec2Position, glm::vec2(0.f), leftLegEndPos, leftLegColl.x);

			std::vector<IKChain::PotentialLinks> potentialLinks = leftLeg->GetPotentialLinks(leftLegColl);
			IKChain::PotentialLinks usedLink;

			if (abs(gravity.x) < 1e-8f) {
				if (potentialLinks[0].links[1].vec2Position.x < potentialLinks[1].links[1].vec2Position.x) {
					usedLink = potentialLinks[0];
				}
				else {
					usedLink = potentialLinks[1];
				}
			}
			else {
				if (potentialLinks[0].links[1].vec2Position.y < potentialLinks[1].links[1].vec2Position.y) {
					usedLink = potentialLinks[0];
				}
				else {
					usedLink = potentialLinks[1];
				}
			}
			leftLeg->SetLink(usedLink);

			float defaultDist = leftLeg->GetTotalLength() * (0.9f);

			float forceAmt = defaultDist - glm::length(vec2Position - leftLeg->GetEnd());
			glm::vec2 dir = glm::normalize(vec2Position - leftLeg->GetEnd());

			glm::vec2 legForce = dir * forceAmt * 50.f;
			if (forceAmt > 0.f) {
				legForce *= legForceMult;
				onFloor = true;
			}
			totalForce += legForce;

		}

		{

			rightLeg->vec2Position = glm::vec2(vec2Position.x + (2.5f * abs(gravityYDir)), vec2Position.y + (2.5f * abs(gravityXDir)));
			glm::vec2 leftLegEndPos;
			if (abs(gravity.y) > 1e-8f)
				leftLegEndPos = glm::vec2(vec2Position.x + 5.f, vec2Position.y + (gravityYDir * 20.f));
			else {
				leftLegEndPos = glm::vec2(vec2Position.x + (gravityXDir * 20.f), vec2Position.y + 5.f);
			}
			glm::vec2 leftLegColl = leftLegEndPos;
			pMap2D->CheckVerticalCollision(vec2Position, glm::vec2(0.f), leftLegEndPos, leftLegColl.y);
			pMap2D->CheckHorizontalCollision(vec2Position, glm::vec2(0.f), leftLegEndPos, leftLegColl.x);

			std::vector<IKChain::PotentialLinks> potentialLinks = rightLeg->GetPotentialLinks(leftLegColl);
			IKChain::PotentialLinks usedLink;

			if (abs(gravity.x) < 1e-8f) {
				if (potentialLinks[0].links[1].vec2Position.x > potentialLinks[1].links[1].vec2Position.x) {
					usedLink = potentialLinks[0];
				}
				else {
					usedLink = potentialLinks[1];
				}
			}
			else {
				if (potentialLinks[0].links[1].vec2Position.y > potentialLinks[1].links[1].vec2Position.y) {
					usedLink = potentialLinks[0];
				}
				else {
					usedLink = potentialLinks[1];
				}
			}
			rightLeg->SetLink(usedLink);

			float defaultDist = leftLeg->GetTotalLength() * (0.9f);

			float forceAmt = defaultDist - glm::length(vec2Position - rightLeg->GetEnd());
			glm::vec2 dir = glm::normalize(vec2Position - rightLeg->GetEnd());
			//if (forceAmt > glm::length(gravity))
			//	forceAmt = glm::length(gravity);
			//if (forceAmt > 0.f) {
			glm::vec2 legForce = dir * forceAmt * 50.f;
			if (forceAmt > 0.f) {
				legForce *= legForceMult;
				onFloor = true;
			}
			totalForce += legForce;


			//	}
		}
	}
	accel += (totalForce + movement) * static_cast<float>(dElapsedTime);
	accel *= 0.99f;

	if (onFloor && glm::length(movement) < 1e-8f && abs(gravity.x) < 1e-8f)
		accel.x *= 0.9f;
	if (onFloor && glm::length(movement) < 1e-8f && abs(gravity.y) < 1e-8f)
		accel.y *= 0.9f;

	glm::vec2 endPos = vec2Position + (accel) * static_cast<float>(dElapsedTime);
	if (pMap2D->CheckHorizontalCollision(vec2Position, glm::vec2(0.2f), endPos, endPos.x)) {
		accel.x = 0.f;
	}
		

	if (pMap2D->CheckVerticalCollision(vec2Position, glm::vec2(0.2f), endPos, endPos.y)) {
		accel.y = 0.f;
	}



	vec2Position += (accel) * static_cast<float>(dElapsedTime);

	tail->vec2Position = vec2Position;
	tail->AddForce(FabrikChain::WHOLE, gravity, dElapsedTime);
	//tail->AddForce(FabrikChain::FRONT, totalForce, dElapsedTime);

	//torso->AddForce(FabrikChain::WHOLE, glm::vec2(0.f, -100.f), dElapsedTime);
	torso->vec2Position = vec2Position;
	torso->AddForce(FabrikChain::FRONT, -gravity * 2.5f, dElapsedTime);

	if (abs(gravityYDir) > 1e-8f)
		torso->AddForce(FabrikChain::FRONT, glm::vec2(accel.x, gravityYDir * - 35.f));
	else 
		torso->AddForce(FabrikChain::FRONT, glm::vec2(gravityXDir * -35.f, accel.y));


	tail->Update(dElapsedTime);
	torso->Update(dElapsedTime);

	leftLeg->Update(dElapsedTime);
	rightLeg->Update(dElapsedTime);

	InteractWithMap();
	LegInteraction();
	
	tpThisFrame = false;

	return true;
}

/**
 @brief Set up the OpenGL display environment before rendering
 */
void CPlayer2D::PreRender(void)
{
	// Activate blending mode
	//glEnable(GL_BLEND);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//// Activate the shader
	//CShaderManager::GetInstance()->Use(sShaderName);
	torso->PreRender();
	tail->PreRender();
	leftLeg->PreRender();
	rightLeg->PreRender();


}

/**
 @brief Render this instance
 */
void CPlayer2D::Render(void)
{
	iTextureID = waypointTexture;
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(wayPointPos, 0));
	model = glm::rotate(model, 0.f, glm::vec3(0.0f, 0.0f, 1.0f));
	model = glm::scale(model, glm::vec3(20.f, 20.f, 1.0f));

	CEntity2D::PreRender();
	CEntity2D::Render();
	CEntity2D::PostRender();

	torso->Render();
	tail->Render();
	leftLeg->Render();
	rightLeg->Render();


	//model = glm::mat4(1.0f);
	//model = glm::translate(model, glm::vec3(vec2Position, 0.0f));

	////model = glm::translate(model, glm::vec3(0.5f * pSettings->TILE_WIDTH, 0.5f * pSettings->TILE_HEIGHT, 0.0f));
	////model = glm::rotate(model, glm::radians(rotate), glm::vec3(0.0f, 0.0f, 1.0f));
	////model = glm::translate(model, glm::vec3(-0.5f * pSettings->TILE_WIDTH, -0.5f * pSettings->TILE_HEIGHT, 0.0f));

	//model = glm::scale(model, glm::vec3(25.0f, 25.0f, 1.0f));
	//
	//// note: currently we set the projection matrix each frame, but since the projection 
	//// matrix rarely changes it's often best practice to set it outside the main loop only once.
	//CShaderManager::GetInstance()->pActiveShader->setMat4("Model", model);
	//CShaderManager::GetInstance()->pActiveShader->setMat4("Projection", projection);
	//unsigned int colourLoc = glGetUniformLocation(CShaderManager::GetInstance()->pActiveShader->ID, "ColourTint");
	//glUniform4fv(colourLoc, 1, glm::value_ptr(vec4ColourTint));

	//// bind textures on corresponding texture units
	//glActiveTexture(GL_TEXTURE0);
	//// Get the texture to be rendered
	//glBindTexture(GL_TEXTURE_2D, iTextureID);
	//	//CS: Render the animated sprite
	//	glBindVertexArray(VAO);
	//		pAnimatedSprites->Render();
	//	glBindVertexArray(0);
	//glBindTexture(GL_TEXTURE_2D, 0);

	return;
}

/**
 @brief PostRender Set up the OpenGL display environment after rendering.
 */
void CPlayer2D::PostRender(void)
{
	// Disable blending
	torso->PostRender();
	tail->PostRender();
	leftLeg->PostRender();
	rightLeg->PostRender();

	glDisable(GL_BLEND);
}

void CPlayer2D::TpPlayer(glm::vec2 pos, float gravityXDir, float gravityYDir)
{
	vec2Position = pos;
	rightLeg->vec2Position = glm::vec2(pos.x + (2.5f * abs(gravityYDir)), pos.y + (2.5f * abs(gravityXDir)));
	glm::vec2 rightLegEndPos;
	if (abs(gravity.y) > 1e-8f)
		rightLegEndPos = glm::vec2(vec2Position.x + 5.f, vec2Position.y + (gravityYDir * 20.f));
	else {
		rightLegEndPos = glm::vec2(vec2Position.x + (gravityXDir * 20.f), vec2Position.y + 5.f);
	}

	rightLeg->SetLink(rightLeg->GetPotentialLinks(rightLegEndPos)[0]);


//	glm::vec2 leftLegEndPos;
	leftLeg->vec2Position = glm::vec2(pos.x - (2.5f * abs(gravityYDir)), pos.y - (2.5f * abs(gravityXDir)));
	glm::vec2 leftLegEndPos;
	if (abs(gravity.y) > 1e-8f)
		leftLegEndPos = glm::vec2(vec2Position.x - 5.f, vec2Position.y + (gravityYDir * 20.f));
	else {
		leftLegEndPos = glm::vec2(vec2Position.x + (gravityXDir * 20.f), vec2Position.y - 5.f);
	}

	leftLeg->SetLink(leftLeg->GetPotentialLinks(leftLegEndPos)[0]);

	tpThisFrame = true;
}

/**
 @brief Let player interact with the map. You can add collectibles such as powerups and health here.
 */
void CPlayer2D::InteractWithMap(void)
{
	int iPositionX = 0;
	int iPositionY = 0;
	if (pMap2D->GetTileIndexAtPosition(vec2Position, iPositionX, iPositionY) == false)
		return;

	switch (pMap2D->GetMapInfo(iPositionY, iPositionX))
	{
	//case 2:
	//	// Erase the tree from this position
	//	pMap2D->SetMapInfo(iPositionY, iPositionX, 0);
	//	// Increase the Tree by 1
	//	pInventoryItem = pInventoryManager->GetItem("Tree");
	//	pInventoryItem->Add(1);
	//	break;
	//case 10:
	//	// Erase the life from this position
	//	pMap2D->SetMapInfo(iPositionY, iPositionX, 0);
	//	// Increase the lives by 1
	//	pInventoryItem = pInventoryManager->GetItem("Lives");
	//	pInventoryItem->Add(1);
	//	break;
	//case 20:
	//	// Decrease the health by 1
	//	pInventoryItem = pInventoryManager->GetItem("Health");
	//	pInventoryItem->Remove(1);
	//	break;
	//case 21:
	//	// Increase the health
	//	pInventoryItem = pInventoryManager->GetItem("Health");
	//	pInventoryItem->Add(1);
	//	break;
	case 99:
		// Level has been completed
		CGameManager::GetInstance()->bLevelCompleted = true;
		break;

	case 250:
		pInventoryItem = pInventoryManager->GetItem("DrawChances");
		pInventoryItem->Add(5);
		break;
	case 400:
		checkPointPos = vec2Position;
		pInventoryItem = pInventoryManager->GetItem("DrawChances");
		pInventoryItem->Add(5);
		break;
	case 450:
		pInventoryItem = pInventoryManager->GetItem("Key");
		pInventoryItem->Add(1);
		pMap2D->SetMapInfo(iPositionY, iPositionX, 0);
		break;
	case 600:
		if (pKeyboardController->IsKeyPressed(GLFW_KEY_V)) {
			BreakableObjManager* manager = BreakableObjManager::GetInstance();
			manager->ToggleLever();
		}
	default:
		break;
	}
}

/**
 @brief Update the health and lives.
 */
void CPlayer2D::UpdateHealthLives(void)
{
	// Update health and lives
	pInventoryItem = pInventoryManager->GetItem("Health");
	// If health is less than or equal to 0, then reduce the lives by 1
	if (pInventoryItem->GetCount() <= 0)
	{
		// Reset the Health to max value
		pInventoryItem->iItemCount = pInventoryItem->GetMaxCount();
		// But we reduce the lives by 1.
		pInventoryItem = pInventoryManager->GetItem("Lives");
		pInventoryItem->Remove(1);

		cout << pInventoryItem->GetCount() << endl;
		// Check if there is no lives left...
		if (pInventoryItem->GetCount() <= 0)
		{
			// Player loses the game
			CGameManager::GetInstance()->bPlayerLost = true;
		}
	}
}

void CPlayer2D::LegInteraction()
{
	
	glm::vec2 rightLegEndPos = rightLeg->GetEnd() + gravityManager->GetGravityDir();
	glm::vec2 leftLegEndPos = leftLeg->GetEnd() + gravityManager->GetGravityDir();

	//int rightEndXIndex;
	//int rightEndYIndex;
	//pMap2D->GetTileIndexAtPosition(rightLegEndPos, rightEndXIndex, rightEndYIndex);

//	int rightVal = pMap2D->GetMapInfo(rightEndYIndex, rightEndXIndex);
	{
		int endXIndex;
		int endYIndex;
		pMap2D->GetTileIndexAtPosition(rightLegEndPos, endXIndex, endYIndex);

		int val = pMap2D->GetMapInfo(endYIndex, endXIndex);
		//std::cout << rightVal << '\n';

		switch (val) {
		case 130:
			PlayerRespawn();
			break;
		}
	}
	{
		int endXIndex;
		int endYIndex;
		pMap2D->GetTileIndexAtPosition(leftLegEndPos, endXIndex, endYIndex);

		int val = pMap2D->GetMapInfo(endYIndex, endXIndex);
		//std::cout << rightVal << '\n';

		switch (val) {
		case 130:
			PlayerRespawn();
			break;
		}
	}
}

void CPlayer2D::PlayerRespawn()
{
	pInventoryItem = pInventoryManager->GetItem("DrawChances");
	pInventoryItem->Add(5);
	//tpThisFrame = true;
	gravity = gravityManager->GetGravity();

	float gravityYDir = 0.f;
	if (abs(gravity.y) > 1e-8f)
		gravityYDir = gravity.y / abs(gravity.y);
	float gravityXDir = 0.f;
	if (abs(gravity.x) > 1e-8f)
		gravityXDir = gravity.x / abs(gravity.x);

	accel = glm::vec2(0.f);
	TpPlayer(checkPointPos, gravityXDir, gravityYDir);
}
