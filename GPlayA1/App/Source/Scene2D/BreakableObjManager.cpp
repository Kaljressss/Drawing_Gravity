#include "BreakableObjManager.h"

void BreakableObjManager::ToggleLever()
{

	leverOn = !leverOn;
	
	if (leverOn) {
		for (int i = 0; i < blockPos.size(); ++i) {
			int xIndex = -1;
			int yIndex = -1;

			map->GetTileIndexAtPosition(blockPos[i], xIndex, yIndex);

			map->SetMapInfo(yIndex, xIndex, 0);
		}
	}
	else {
		for (int i = 0; i < blockPos.size(); ++i) {
			int xIndex = -1;
			int yIndex = -1;

			map->GetTileIndexAtPosition(blockPos[i], xIndex, yIndex);

			map->SetMapInfo(yIndex, xIndex, 167);
		}
	}

}

BreakableObjManager::BreakableObjManager() {
	map = CMap2D::GetInstance();

	
	blockPos = map->GetObstaclePos(std::vector<int>{ 167 });

	leverOn = false;
}