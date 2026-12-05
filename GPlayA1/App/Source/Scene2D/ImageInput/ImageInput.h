#pragma once

#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include <cmath>
// Include CEntity2D
#include "Primitives/Entity2D.h"

#include "../Library/Source/Inputs/MouseController.h"
#include "../Library/Source/Inputs/KeyboardController.h"

#include "../Source/System/ImageLoader.h"

#include "../Source/Primitives/MeshBuilder.h"

#include "../App/Source/Scene2D/NeuralNetwork/NeuralNetwork.h"

#include "../App/Source/Scene2D/NeuralNetwork/ParseNPY.h"

#include "../App/Source/Scene2D/GravityManager.h"

#include "../App/Source/Scene2D/InventoryManager.h"

#include <vector>

#include <iostream>

class ImageInput : public CEntity2D {
public:

	enum class ShapeDrawn {
		BOTTLECAP,
		AXE,
		BREAD,
		DOOR
	};

	static ShapeDrawn selected;

	static std::vector<unsigned int> shapeSprites;

	ImageInput(glm::vec2 basePosition, int canvasSize);
	~ImageInput() {
		delete network;
	};

	void AddStroke(glm::vec2 strokeStart, glm::vec2 strokeEnd);

	bool Update(const double dt);

	void PreRender();
	void Render();
	void PostRender();

	std::vector<float> GetValues(int scale);

	std::vector<std::vector<float>> ScaleValues(std::vector<std::vector<float>>& values, int scale);

	void SetValues(const std::vector<std::vector<float>>& values) { if (this->values.size() == values.size() && this->values[0].size() == values[0].size())  this->values = values; }

	void CenterImage();

private:
	CInventoryManager* inventory;

	GravityManager* gravityManager;

	float inkRadius = 13.f;
	float aliasRadius = 5.f;

	const float maxValue = 255.f;

	std::vector<std::vector<float>> values;

	std::vector<glm::vec2> strokePos;

	std::vector<std::vector<uint8_t>> doorDrawings;
	std::vector<std::vector<uint8_t>> axeDrawings;
	std::vector<std::vector<uint8_t>> bottlecapDrawings;
	std::vector<std::vector<uint8_t>> breadDrawings;

	glm::vec2 prevMousePos;

	glm::vec2 basePos;

	bool wasDrawing = false;

	const float indexSize = 2.5;
	//const float indexSize = 20.f;

	NeuralNetwork* network;

	CMouseController* mouseController;
	CKeyboardController* keyboardController;

	unsigned int tileSpriteID;
};