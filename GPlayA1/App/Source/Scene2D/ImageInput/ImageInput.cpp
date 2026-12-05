#include "ImageInput.h"

ImageInput::ShapeDrawn ImageInput::selected;

std::vector<unsigned int> ImageInput::shapeSprites;

ImageInput::ImageInput(glm::vec2 basePosition, int canvasSize)
{

	//std::vector<std::vector<uint8_t>> bottleCapDrawings = LoadNpy("bottlecap.npy");
	//std::vector<std::vector<uint8_t>> axeDrawings = LoadNpy("axe.npy");
	//std::vector<std::vector<uint8_t>> breadDrawings = LoadNpy("bread.npy");
	//doorDrawings = LoadNpy("door.npy");
	//axeDrawings = LoadNpy("axe.npy");
	//bottlecapDrawings = LoadNpy("bottlecap.npy");
	//breadDrawings = LoadNpy("bread.npy");
	selected = ShapeDrawn::AXE;

	inventory = CInventoryManager::GetInstance();

	values.resize(canvasSize);

	for (int i = 0; i < canvasSize; ++i) {
		std::vector<float> xDim(canvasSize);
		for (int f = 0; f < canvasSize; ++f) {
			xDim[f] = 1.f;
		}
		values[i] = xDim;
	}
	basePos = basePosition;

	mouseController = CMouseController::GetInstance();
	keyboardController = CKeyboardController::GetInstance();

	prevMousePos = glm::vec2(mouseController->GetMousePositionX(), mouseController->GetMousePositionY());

	tileSpriteID = CImageLoader::GetInstance()->LoadTextureGetID("Image/whitesquare.png", true);

	projection = glm::ortho(0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowWidth", 800.0f),
		0.0f,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f),
		-1.0f, 1.0f);

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	p2DMesh = CMeshBuilder::GenerateQuad(glm::vec4(1, 1, 1, 1), 1, 1);

	network = new NeuralNetwork("test");

	gravityManager = GravityManager::GetInstance();
	shapeSprites.resize(4);
	shapeSprites[(int) ShapeDrawn::BOTTLECAP] = CImageLoader::GetInstance()->LoadTextureGetID("Image/bottlecap.png", true);
	shapeSprites[(int)ShapeDrawn::AXE] = CImageLoader::GetInstance()->LoadTextureGetID("Image/axe.png", true);
	shapeSprites[(int)ShapeDrawn::BREAD] = CImageLoader::GetInstance()->LoadTextureGetID("Image/bred.png", true);
	shapeSprites[(int)ShapeDrawn::DOOR] = CImageLoader::GetInstance()->LoadTextureGetID("Image/doorgun.png", true);

}

void ImageInput::AddStroke(glm::vec2 strokeStart, glm::vec2 strokeEnd)
{


	strokeStart = glm::vec2(strokeStart.x,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f) - strokeStart.y);

	strokeEnd = glm::vec2(strokeEnd.x,
		CSettings::GetInstance()->cSimpleIniA.GetFloatValue("Size", "iWindowHeight", 600.0f) - strokeEnd.y);

	if (strokeStart.x < basePos.x || strokeStart.x > basePos.x + (values[0].size() * indexSize) || strokeStart.y < basePos.y || strokeStart.y > basePos.y + (values.size() * indexSize)) {
		return; //if not in canvas return
	}
	if (strokeEnd.x < basePos.x || strokeEnd.x > basePos.x + (values[0].size() * indexSize) || strokeEnd.y < basePos.y || strokeEnd.y > basePos.y + (values.size() * indexSize)) {
		return; //if not in canvas return
	}

	float dx = strokeEnd.x - strokeStart.x;
	float dy = strokeEnd.y - strokeStart.y;

	if (abs(dx) < 1e-8f && abs(dy) < 1e-8f) {

		//for (int i = 0; i < values.size(); ++i) {
		//	for (int f = 0; f < values[i].size(); ++f) {
		//		glm::vec2 centerPos = glm::vec2{ f, i } *indexSize + indexSize / 2;
		//		if (glm::length(strokeStart - centerPos) <= inkRadius) {
		//			values[i][f] = 0.f;
		//		}
		//	}
		//}
		return;
	}

	glm::vec2 nearestStartIndex{ std::floor((strokeStart.x - basePos.x) / indexSize), std::floor((strokeStart.y - basePos.y) / indexSize) };
	glm::vec2 nearestStartCoord = nearestStartIndex * indexSize + basePos + indexSize / 2;

	int indexDiff = std::ceil((inkRadius + aliasRadius) / indexSize);

	if (abs(dx) > indexSize * 0.5f) {
		//	std::vector<float> yMod{ inkRadius, -inkRadius };
		float gradient = dy / dx;

		int xBoxes = std::ceil(abs(dx) / indexSize);


		for (int i = 0; i <= xBoxes; ++i) {
			int pointMod = i * dx / abs(dx);
			glm::vec2 currPos{ strokeStart.x + pointMod * indexSize, strokeStart.y + (pointMod * indexSize) * gradient };
			//glm::vec2 currPos{ nearestStartCoord.x + pointMod * indexSize * indexSize * 0.5f, nearestStartCoord.y + (pointMod * indexSize) * gradient + indexSize * 0.5f };
			glm::vec2 currIndex{ std::floor((currPos.x - basePos.x) / indexSize), std::floor((currPos.y - basePos.y) / indexSize) };
			//currIndex.x = nearestStartIndex.x + pointMod;
			//currIndex.y = nearestStartIndex.y + std::floor((pointMod * indexSize) * gradient / indexSize);
			for (int f = -indexDiff - 1; f <= indexDiff; ++f) {
				for (int j = -indexDiff - 1; j <= indexDiff; ++j) {
					//if ((j * indexSize + currPos.x) < basePos.x || (j * indexSize + currPos.x) > (values[0].size() + 1) * indexSize + basePos.y || (f * indexSize + currPos.y) < basePos.y || (f * indexSize + currPos.y) > ((values.size() + 1) * indexSize + basePos.y))
					//	continue;

					if ((j + currIndex.x) < 0 || (j + currIndex.x) > values[0].size() - 1 || (f + currIndex.y) < 0 || (f + currIndex.y) > values.size() - 1)
						continue;
					//float dist = glm::length(currPos - glm::vec2{ j * indexSize + currPos.x + indexSize * 0.5f, f * indexSize + currPos.y + indexSize * 0.5f }) - inkRadius;
					glm::vec2 indexPos = glm::vec2{ (currIndex.x + j) * indexSize + indexSize * 0.5f + basePos.x, (currIndex.y + f) * indexSize + indexSize * 0.5f + basePos.y};
					float dist = (glm::length(currPos - indexPos) - inkRadius);
					if (glm::clamp(dist / indexSize, 0.f, 1.f) <= values[static_cast<int>(f + currIndex.y)][static_cast<int>(j + currIndex.x)])
						values[static_cast<int>(f + currIndex.y)][static_cast<int>(j + currIndex.x)] = glm::clamp(dist / indexSize, 0.f, 1.f);

				}
			}
		}
	}
	if (abs(dy) > indexSize * 0.5f) {

		//	std::vector<float> xMod{ inkRadius, -inkRadius };
		float gradient = dx / dy;

		int yBoxes = std::ceil(abs(dy) / indexSize);

		

		for (int i = 0; i <= yBoxes; ++i) {
			int pointMod = i * dy / abs(dy);
			glm::vec2 currPos{ strokeStart.x + (pointMod * indexSize) * gradient , strokeStart.y + pointMod * indexSize};
			glm::vec2 currIndex{ std::floor((currPos.x - basePos.x) / indexSize), std::floor((currPos.y - basePos.y) / indexSize) };
			for (int f = -indexDiff; f <= indexDiff; ++f) {
				for (int j = -indexDiff; j <= indexDiff; ++j) {
					//if ((j * indexSize + currPos.x) < basePos.x || (j * indexSize + currPos.x) > (values[0].size() + 1) * indexSize + basePos.y || (f * indexSize + currPos.y) < basePos.y || (f * indexSize + currPos.y) > (values.size() + 1) * indexSize + basePos.y)
					//	continue;

					if ((j + currIndex.x) < 0 || (j + currIndex.x) > values[0].size() - 1 || (f + currIndex.y) < 0 || (f + currIndex.y) > values.size() - 1)
						continue;
					glm::vec2 indexPos = glm::vec2{ (currIndex.x + j) * indexSize + indexSize * 0.5f + basePos.x, (currIndex.y + f) * indexSize + indexSize * 0.5f + basePos.y };
					float dist = (glm::length(currPos - indexPos) - inkRadius);

					//float dist = (glm::length(currPos - glm::vec2{ (currIndex.x + j) * indexSize + indexSize * 0.5f, (currIndex.y + f) * indexSize + indexSize * 0.5f}) - inkRadius);
					if (glm::clamp(dist / indexSize, 0.f, 1.f) <= values[static_cast<int>(f + currIndex.y)][static_cast<int>(j + currIndex.x)])
						values[static_cast<int>(f + currIndex.y)][static_cast<int>(j + currIndex.x)] = glm::clamp(dist / indexSize, 0.f, 1.f);

				}
			}
		}
	}
}


bool ImageInput::Update(const double dt) {
	if (mouseController->IsButtonDown(0)) {
		AddStroke(prevMousePos, glm::vec2(mouseController->GetMousePositionX(), mouseController->GetMousePositionY()));
	}
	
	//if (keyboardController->IsKeyPressed(GLFW_KEY_M)) {
	//	CenterImage();
	//	std::vector<float> vals = GetValues(28);
	//	
	//	int dimension = 28;
	//	int scale = 9;
	//	for (int i = 0; i < dimension; ++i) {
	//		for (int f = 0; f < dimension; ++f) {
	//			std::cout << vals[i * dimension + f] << " ";
	//			for (int j = 0; j < scale; ++j) {
	//				for (int k = 0; k < scale; ++k) {

	//					values[i * scale + j][f * scale + k] = static_cast<float>(1.f - vals[i * dimension + f]);
	//				}
	//			}

	//			//	values[i][f] = static_cast<float>(1.f - vals[i * dimension + f]);

	//		}
	//		std::cout << '\n';
	//	}
	//}
	

	if (keyboardController->IsKeyPressed(GLFW_KEY_R)) {
		CenterImage();
		std::vector<float> vals = GetValues(28);
		for (size_t i = 0; i < values.size(); ++i) {
			for (size_t f = 0; f < values[0].size(); ++f) {
				
				values[i][f] = 1.f;
			}
		}
		std::cout << '\n';
		network->SetInput(vals);
		network->CalculateOutput(true);

		int selectedIndex = 0;
		float selectedValue = 0.f;
		bool confident = false;

		for (int i = 0; i < network->GetOutput().size(); ++i) {
			if (network->GetOutput()[i]->GetValue() > selectedValue) {
				selectedIndex = i;
				selectedValue = network->GetOutput()[i]->GetValue();
				if (selectedValue > 0.5f)
					confident = true;
				else
					confident = false;
			}
		}
		if (false)
			std::cout << "Not confident enough \n";
		else {

			CInventoryItem* item = inventory->GetItem("DrawChances");


			if (selectedIndex == 0) {
				std::cout << "bottlecap \n";
				selected = ShapeDrawn::BOTTLECAP;
					//gravityManager->SetDirection(GravityManager::GravityDir::UP);
			}
			if (selectedIndex == 1) {
				std::cout << "axe \n";
				selected = ShapeDrawn::AXE;
					//	gravityManager->SetDirection(GravityManager::GravityDir::DOWN);
			}
			if (selectedIndex == 2) {
				std::cout << "bread \n";
				selected = ShapeDrawn::BREAD;
					//		gravityManager->SetDirection(GravityManager::GravityDir::LEFT);
			}
			if (selectedIndex == 3) {
				selected = ShapeDrawn::DOOR;
				std::cout << "door \n";
					//	gravityManager->SetDirection(GravityManager::GravityDir::RIGHT);
			}
			std::cout << selectedValue << '\n';
			
		}
	}

		//selected = selectedIndex;
		int index = 10;
		int dimension = 28;
		int scale = 9;
		//for (int i = 0; i < dimension; ++i) {
		//	for (int f = 0; f < dimension; ++f) {
		//		std::cout << vals[i * dimension + f] << " ";
		//		for (int j = 0; j < scale; ++j) {
		//			for (int k = 0; k < scale; ++k) {
		//				
		//				values[i * scale + j][f * scale + k] = static_cast<float>(1.f - vals[i * dimension + f]);
		//			}
		//		}

		//	//	values[i][f] = static_cast<float>(1.f - vals[i * dimension + f]);

		//	}
		//	std::cout << '\n';
		//}
	

	if (keyboardController->IsKeyPressed(GLFW_KEY_F)) {
		CInventoryItem* item = inventory->GetItem("DrawChances");
		if (item->GetCount() > 0) {
			item->Remove(1);
			if (selected == ShapeDrawn::BOTTLECAP) {
				gravityManager->SetDirection(GravityManager::GravityDir::UP);
			}
			else if (selected == ShapeDrawn::AXE) {
				gravityManager->SetDirection(GravityManager::GravityDir::DOWN);
			}
			else if (selected == ShapeDrawn::BREAD) {
				gravityManager->SetDirection(GravityManager::GravityDir::LEFT);
			}
			else if (selected == ShapeDrawn::DOOR) {
				gravityManager->SetDirection(GravityManager::GravityDir::RIGHT);
			}
		}
	}
	


	/*if (keyboardController->IsKeyPressed(GLFW_KEY_P)) {
		int index = rand() % doorDrawings.size();
		int dimension = 28;
		int scale = 9;
		for (int i = 0; i < dimension; ++i) {
			for (int f = 0; f < dimension; ++f) {
				for (int j = 0; j < scale; ++j) {
					for (int k = 0; k < scale; ++k) {
						values[i * scale + j][f * scale + k] = static_cast<float>(1.f - doorDrawings[index][(dimension - i - 1) * dimension + f] / 255.f);
					}

				}
			}
		}
	}
	if (keyboardController->IsKeyPressed(GLFW_KEY_O)) {
		int index = rand() % doorDrawings.size();
		int dimension = 28;
		int scale = 9;
		for (int i = 0; i < dimension; ++i) {
			for (int f = 0; f < dimension; ++f) {
				for (int j = 0; j < scale; ++j) {
					for (int k = 0; k < scale; ++k) {
						values[i * scale + j][f * scale + k] = static_cast<float>(1.f - bottlecapDrawings[index][(dimension - i - 1) * dimension + f] / 255.f);
					}

				}
			}
		}
	}
	if (keyboardController->IsKeyPressed(GLFW_KEY_L)) {
		int index = rand() % doorDrawings.size();
		int dimension = 28;
		int scale = 9;
		for (int i = 0; i < dimension; ++i) {
			for (int f = 0; f < dimension; ++f) {
				for (int j = 0; j < scale; ++j) {
					for (int k = 0; k < scale; ++k) {
						values[i * scale + j][f * scale + k] = static_cast<float>(1.f - breadDrawings[index][(dimension - i - 1) * dimension + f] / 255.f);
					}

				}
			}
		}
	}
	if (keyboardController->IsKeyPressed(GLFW_KEY_K)) {
		int index = rand() % doorDrawings.size();
		int dimension = 28;
		int scale = 9;
		for (int i = 0; i < dimension; ++i) {
			for (int f = 0; f < dimension; ++f) {
				for (int j = 0; j < scale; ++j) {
					for (int k = 0; k < scale; ++k) {
						values[i * scale + j][f * scale + k] = static_cast<float>(1.f - axeDrawings[index][(dimension - i - 1) * dimension + f] / 255.f);
					}

				}
			}
		}
	}*/

	prevMousePos = glm::vec2(mouseController->GetMousePositionX(), mouseController->GetMousePositionY());

	return true;
}

void ImageInput::PreRender() {
	CEntity2D::PreRender();
}

void ImageInput::Render() {
	iTextureID = tileSpriteID;

	for (int i = 0; i < values.size(); ++i) {
		for (int f = 0; f < values[i].size(); ++f) {
			if (values[i][f] >= 1.f)
				continue;
			vec4ColourTint = glm::vec4(1.f, 1.f, 1.f, (1.f - values[i][f]));
			model = glm::mat4(1.0f);
			model = glm::translate(model, glm::vec3(basePos + glm::vec2(f, i) * indexSize, 0.f));
			model = glm::scale(model, glm::vec3(indexSize, indexSize, 1.f));

			//vec4ColourTint = glm::vec4(values[i][f], values[i][f], values[i][f], 1.f - values[i][f]);

			//CEntity2D::PreRender();
			CEntity2D::Render();
			//CEntity2D::PostRender();
		}
	}

}

void ImageInput::PostRender() {
	CEntity2D::PostRender();
}

std::vector<float> ImageInput::GetValues(int scale)
{
	int scaleMult = values.size() / scale;

	std::vector<float> avgVals;
	//avgVals.resize(scaleMult * scaleMult);
	float avg = 0.f;

	std::vector<float> output;
	for (int i = 0; i < scale; ++i) {
		for (int f = 0; f < scale; ++f) {
			for (int r = 0; r < scaleMult; ++r) {
				for (int c = 0; c < scaleMult; ++c) {
					if (r >= values.size() || c >= values[0].size())
						continue;

					avgVals.push_back((values[r + (scale - 1 - i) * scaleMult][c + f * scaleMult]));
				}
			}
			for (int k = 0; k < avgVals.size(); ++k) {
				avg += avgVals[k];
			}
			avg /= (scaleMult * scaleMult);
			output.push_back(1.f - avg);
			avgVals.clear();
			avg = 0.f;
		}
	}

	return output;
}

std::vector<std::vector<float>> ImageInput::ScaleValues(std::vector<std::vector<float>>& values, int scale)
{
	int scaleMult = scale / values.size(); //scale up
	//std::vector<float> avgVals;
	////avgVals.resize(scaleMult * scaleMult);
	//float avg = 0.f;
	std::vector<std::vector<float>> output;
	for (int i = 0; i < values.size(); ++i) {
		std::vector<float> xDim;
		for (int f = 0; f < values[i].size(); ++f) {
			for (int r = 0; r < scaleMult; ++r) {
				for (int c = 0; c < scaleMult; ++c) {
					if (r >= values.size() || c >= values[0].size())
						continue;
					this->values[i * scaleMult + r][f * scaleMult + c] = values[(i)][f] / 255.f;
					//avgVals.push_back(1.f - values[r + (scale - 1 - i) * scaleMult][c + f * scaleMult]);
				}
			}
			//for (int i = 0; i < avgVals.size(); ++i) {
			//	avg += avgVals[i];
			//}
			//avg /= (scaleMult * scaleMult);
			//xDim.push_back(avg);
			//avgVals.clear();
			//avg = 0.f;
		}
		output.push_back(xDim);
	}
	//values = output;
	return output;
}

void ImageInput::CenterImage()
{
	int minX = values[0].size();
	int maxX = 0;
	int minY = values.size();
	int maxY = 0;



	for (int i = 0; i < values.size(); ++i) {
		for (int f = 0; f < values[i].size(); ++f) {
			if (abs(values[i][f] - 1.f) > 1e-8f) {
				if (f < minX)
					minX = f;
				if (f > maxX)
					maxX = f;
				if (i < minY)
					minY = i;
				if (i > maxY)
					maxY = i;

			}
		}
	}
	if (minX == values[0].size() || minY == values.size()) {
		return; //if no drawing return
	}
	int horizontalOffset = (minX + (values[0].size() - maxX)) / 2;
	int verticalOffset = (minY + (values.size() - maxY)) / 2;
	std::cout << horizontalOffset << " " << verticalOffset << " " << '\n';
	std::vector<std::vector<float>> newValues(values.size(), std::vector<float>(values[0].size(), 1.f));

	for (int i = 0; i <= abs(minY - maxY); ++i) {
		for (int f = 0; f <= abs(minX - maxX); ++f) {
			newValues[verticalOffset + i][horizontalOffset + f] = values[minY + i][minX + f];
		}
	}
	values = newValues;
}
