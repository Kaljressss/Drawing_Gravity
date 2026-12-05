#pragma once

#include <fstream>
#include <vector>
#include <string>
#include <iostream>
#include <random>  

inline std::vector<std::vector<uint8_t>> LoadNpy(std::string fileName) {
//	fileName = fileName + ".npy";
	std::ifstream file("../App/Source/Scene2D/NeuralNetwork/" + fileName, std::ios::binary);
	if (!file)
		std::cout << fileName << " not found \n";

	//brightness is 0-255 so use uint8_t (1 byte)
	//max value of byte is 2^(num of bytes) - 1

	const int skipNum = 8;
	file.seekg(skipNum); //skip first 8 bytes

	uint16_t headerLength; //header length can be 0-65535
	file.read(reinterpret_cast<char*>(&headerLength), 2);

	file.seekg(headerLength, std::ios::cur); //skip header

	std::vector<std::vector<uint8_t>> drawings;
	std::vector<uint8_t> drawing(784); //dimensions of drawing is 28*28
	std::vector<std::vector<uint8_t>> allDrawings;
	// 1. Obtain a random seed from the hardware


	while (file.read(reinterpret_cast<char*>(drawing.data()), 784))
		allDrawings.push_back(drawing);
	std::random_device rd;

	// 2. Initialize a generator with the seed
	std::mt19937 g(rd());

	// 3. Shuffle the vector
	std::shuffle(allDrawings.begin(), allDrawings.end(), g);

	for (int i = 0; i < 20000 && i < allDrawings.size(); ++i) {
		drawings.push_back(allDrawings[i]);
	}

	return drawings;
}