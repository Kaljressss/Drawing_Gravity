#include "ChainSpawner.h"

bool ChainSpawner::Init()
{

    map = CMap2D::GetInstance();

    std::vector<glm::vec2> obstaclePos = map->GetObstaclePos(std::vector<int>{ 100 });
    std::vector<glm::vec2> chainPositions = map->GetObstaclePos(std::vector<int>{ 300 });

    chains.reserve(chainPositions.size());

    for (int i = 0; i < chainPositions.size(); ++i) {
        Chain* newChain = new Chain(chainPositions[i], linkAmt, chainLength);
        newChain->InitObstacles(obstaclePos, map->GetTileHalfSize());
        chains.push_back(newChain);
        int xIndex;
        int yIndex;
        map->GetTileIndexAtPosition(chainPositions[i], xIndex, yIndex);
        map->SetMapInfo(yIndex, xIndex, 0);
    }

    gravity = GravityManager::GetInstance();

    return true;
}

bool ChainSpawner::Update(const double dt)
{

    for (Chain* chain : chains) {
        chain->AddForce(FabrikChain::WHOLE,gravity->GetGravity(), dt, "gravity");
        chain->Update(dt);
    }
    return false;
}

void ChainSpawner::Render() {
    for (Chain* chain : chains) {
        chain->PreRender();
        chain->Render();
        chain->PostRender();
    }
}