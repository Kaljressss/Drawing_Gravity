#include "KeyManager.h"

KeyManager::KeyManager()
{
	map = CMap2D::GetInstance();

	std::vector<glm::vec2> keys = map->GetObstaclePos(std::vector<int>{ 450 });
	totalKeys = keys.size();
	numKeys = 0;
}
