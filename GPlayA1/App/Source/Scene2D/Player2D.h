/**
 CPlayer2D
 @brief A class representing the player object
 By: Toh Da Jun
 Date: Mar 2020
 */
#pragma once

// Include Singleton template
#include "DesignPatterns\SingletonTemplate.h"

// Include GLEW
#ifndef GLEW_STATIC
#include <GL/glew.h>
#define GLEW_STATIC
#endif

// Include GLM
#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

// Include CEntity2D
#include "Primitives/Entity2D.h"

// Include the Map2D as we will use it to check the player's movements and actions
#include "Map2D.h"

// Include Keyboard controller
#include "Inputs\KeyboardController.h"
// Include Mouse controller
#include "Inputs\MouseController.h"
// Include ProjectileManager2D
#include "ProjectileManager2D.h"
// Include ShootStatus
#include "ShootStatus.h"

// Include Physics2D
#include "Physics2D.h"

// Include AnimatedSprites
#include "Primitives/SpriteAnimation.h"

// Include InventoryManager
#include "InventoryManager.h"

#include "Player/PlayerBody.h"
#include "Player/PlayerLimb.h"

#include "../App/Source/Scene2D/GravityManager.h"

class CPlayer2D : public CSingletonTemplate<CPlayer2D>, public CEntity2D
{
	friend CSingletonTemplate<CPlayer2D>;
public:

	// Init
	bool Init(void);

	// Reset
	bool Reset(void);

	// Update
	bool Update(const double dElapsedTime);

	// PreRender
	void PreRender(void);

	// Render
	void Render(void);

	// PostRender
	void PostRender(void);

	void TpPlayer(glm::vec2 pos, float gravityXDir, float gravityYDir);

protected:

	unsigned int waypointTexture = 0;
	// Constructor
	CPlayer2D(void);

	// Destructor
	virtual ~CPlayer2D(void);

	// Let player interact with the map
	void InteractWithMap(void);

	// Update the health and lives
	void UpdateHealthLives(void);

	void LegInteraction();

	void PlayerRespawn();

	// Constant variable for jump speed
	const glm::vec2 vec2JumpSpeed = glm::vec2(0.0f, 300.0f);
	// Constant variable for walk speed
	const glm::vec2 vec2WalkSpeed = glm::vec2(100.0f, 100.0f);

	// The vec2 which stores the halfsize of an Entity2D in the Map2D; with reference to the origin which is the centre.
	const glm::vec2 vec2HalfSize = glm::vec2(12.5f, 12.5f);
	glm::vec2 vec2MovementVelocity;

	glm::vec2 checkPointPos = glm::vec2(0.f);
	glm::vec2 wayPointPos = glm::vec2(0.f);

	bool tpThisFrame = false;
	// Handler to the CMap2D instance
	CMap2D* pMap2D;

	// Keyboard Controller singleton instance
	CKeyboardController* pKeyboardController;
	// Mouse Controller singleton instance
	CMouseController* pMouseController;

	// CProjectileManager2D singleton instance
	CProjectileManager2D* pProjectileManager2D;
	// CShootStatus
	CShootStatus cShootStatus;

	// Physics
	CPhysics2D cPhysics2D;

	//CS: Animated Sprite
	CSpriteAnimation* pAnimatedSprites;

	GravityManager* gravityManager;

	// Current colour
	glm::vec4 vec4ColourTint;

	// InventoryManager
	CInventoryManager* pInventoryManager;
	// InventoryItem
	CInventoryItem* pInventoryItem;

	PlayerBody* tail;
	PlayerBody* torso;
	PlayerLimb* leftLeg;
	PlayerLimb* rightLeg;

	glm::vec2 gravity = glm::vec2(0.f, -100.f);

	glm::vec2 accel = glm::vec2(0.f);

	float legForceMult = 1.f;
};

