#include "Pathfinder.h"

void Pathfinder::SetPath(glm::vec2 moveTo)
{

	//std::vector<glm::vec2> adjNodes;
	if (path.size() > 0)
		path.clear();
	int moveToIndexX;
	int moveToIndexY;
	if (!this->map->GetTileIndexAtPosition(moveTo, moveToIndexX, moveToIndexY))
		return;

	moveTo = glm::vec2(moveToIndexX, moveToIndexY);

	std::vector<std::vector<Node*>> map;
	std::vector<Node*> adjNode;
	//std::vector<std::vector<Node*>> map(this->map->GetMap().size(), std::vector<Node*>(this->map->GetMap()[0].size()));
	{
		std::vector<std::vector<int>> tempMap = this->map->GetObstacleMap(obstacleValues);
		for (int i = 0; i < tempMap.size(); ++i) {
			std::vector<Node*> nextRow(tempMap[i].size());
			map.push_back(nextRow);
			for (int f = 0; f < tempMap[i].size(); ++f) {
				
				if (tempMap[i][f] != 0)
					map[i][f] = new Node{ glm::vec2({f, i}), tempMap[i][f], 0 };
				else
					map[i][f] = nullptr;
			}
		}
	}

	//	path.push_back(map[pos.y][pos.x]->pos);

	GetAdj(map, map[pos.y][pos.x], adjNode);
	map[pos.y][pos.x] = nullptr;
	std::vector<Node*> toBeDeleted;
	while (!adjNode.empty()) {
		Node* nextNode = nullptr;
		float dist = 0;

		for (int i = 0; i < adjNode.size(); ++i) {

			if (adjNode[i] == nullptr || adjNode[i] == nextNode)
				continue;


			if (nextNode == nullptr) {
				nextNode = adjNode[i];
				continue;
			}
			float prevDist = sqrt(pow(nextNode->pos.x - moveTo.x, 2) + pow(nextNode->pos.y - moveTo.y, 2));
			dist = sqrt(pow(adjNode[i]->pos.x - moveTo.x, 2) + pow(adjNode[i]->pos.y - moveTo.y, 2));

			if (adjNode[i]->moveCost * 10 + dist < nextNode->moveCost * 10 + prevDist) {
				nextNode = adjNode[i];
			}
		}

		if (nextNode != nullptr && nextNode->pos == moveTo) {
			Node* currentNode = nextNode;
			while (currentNode != nullptr) {
				path.push_back(currentNode->pos);
				Node* temp = currentNode;
				currentNode = currentNode->parent;
				//toBeDeleted.push_back(temp);
			}
			break;
		}
		if (nextNode != nullptr) {
			GetAdj(map, nextNode, adjNode);
			toBeDeleted.push_back(nextNode);

		}
		else {
			break;
		}



	}

	for (int i = 0; i < map.size(); ++i) {
		for (int f = 0; f < map[i].size(); ++f) {
			if (map[i][f] != nullptr)
				delete map[i][f];
		}
	}
	//for (int i = 0; i < adjNode.size(); ++i) {
	//	delete adjNode[i];
	//}
	for (Node* toDelete : toBeDeleted) {
		delete toDelete;
	}
}

void Pathfinder::GetAdj(std::vector<std::vector<Node*>>& map, Node* pos, std::vector<Node*>& adjNodes)
{
	std::vector<glm::vec2> dir = {
		{0,1},
		{0, -1},
		{1, 0},
		{-1,0},

	};
	/*		{1, 1},
		{-1, 1},
		{1, -1},
		{-1, -1}
	*/

	for (int i = 0; i < dir.size(); ++i) {
		glm::vec2 adjPos = pos->pos + dir[i];

		if (adjPos.x < 0 || adjPos.x >= map[0].size() || adjPos.y < 0 || adjPos.y >= map.size()) {
			continue;
		}

		if (map[static_cast<int>(adjPos.y)][static_cast<int>(adjPos.x)] != nullptr) {
			map[static_cast<int>(adjPos.y)][static_cast<int>(adjPos.x)]->moveCost = pos->moveCost + sqrt(dir[i].x * dir[i].x + dir[i].y * dir[i].y); //prioritize vertical movement slightly to make it look nicer
			map[static_cast<int>(adjPos.y)][static_cast<int>(adjPos.x)]->parent = pos;
			adjNodes.push_back(map[static_cast<int>(adjPos.y)][static_cast<int>(adjPos.x)]);
			map[static_cast<int>(adjPos.y)][static_cast<int>(adjPos.x)] = nullptr;
			map[static_cast<int>(pos->pos.y)][static_cast<int>(pos->pos.x)] = nullptr;

		}
	}
	adjNodes.erase(std::remove(adjNodes.begin(), adjNodes.end(), pos), adjNodes.end());
}

glm::vec2 Pathfinder::Move()
{
	if (path.empty()) {
		return pos;
	}
	if (path.back() == pos)
		path.pop_back();
	if (path.empty()) {
		return glm::vec2(0.f);
	}
	pos = path.back();

//	glm::vec2 targetPos = 
	
	glm::vec2 obstaclePos = glm::vec2(pos.x * map->GetTileHalfSize().x + map->GetTileHalfSize().x, (map->GetSettings()->cSimpleIniA.GetIntValue("NumTiles", "NUM_TILES_YAXIS", 24) - 1 - pos.y) * map->GetTileHalfSize().y + map->GetTileHalfSize().y);

	path.pop_back();
	return obstaclePos;

}
