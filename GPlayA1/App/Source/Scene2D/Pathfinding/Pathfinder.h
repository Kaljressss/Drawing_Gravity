#pragma once

#include <vector>

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include "../App/Source/Scene2D/Map2D.h"


class Pathfinder
{
private:

	struct Node {
		glm::vec2 pos;
		int value;
		int moveCost;
		Node* parent = nullptr;
	};

	//glm::vec2 pos;

	CMap2D* map;

	std::vector<glm::vec2> path;

	glm::vec2 pos;

	std::vector<int> obstacleValues;
public:
	

	void SetPath(glm::vec2 moveTo);

	void SetObstacleValues(std::vector<int> values) { obstacleValues = values; };

	void GetAdj(std::vector<std::vector<Node*>>& map, Node* pos, std::vector<Node*>& adjNodes);

	glm::vec2 Move();

	glm::vec2 GetPos() {
		if (path.empty())
			return glm::vec2(pos.x * map->GetTileSize().x + map->GetTileHalfSize().x, pos.y * map->GetTileSize().y + map->GetTileHalfSize().y);
		//if (path.empty())
		//	return


		int backIndex = 2;


		if (path.size() < backIndex) {
			backIndex = path.size();
		}


		return glm::vec2(path[path.size() - backIndex].x * map->GetTileSize().x + map->GetTileHalfSize().x, path[path.size() - backIndex].y * map->GetTileSize().y + map->GetTileHalfSize().y);
	}

	void SetMap(CMap2D* newMap) { map = newMap; };

	void SetPos(glm::vec2 newPos) { 
		int newPosX;
		int newPosY;
		map->GetTileIndexAtPosition(newPos, newPosX, newPosY);
		pos = glm::vec2(newPosX, newPosY);
	};

	void ClearPath() { path.clear(); };

	std::vector<glm::vec2> GetPath() { return path; };

	glm::vec2 NextDir() {
		if (!path.empty() && path.back() == pos)
			path.pop_back();
		if (path.empty()) {
			return glm::vec2(0.f);
		}
		return path.back() - pos;
	};

	Pathfinder() {
	};
};

