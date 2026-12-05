#pragma once

#include <vector>
#include <cmath>
#include "Layers.h"
#include "json/json.hpp"
#include <fstream>

class NeuralNetwork
{
private:
	std::vector<Layers*> layers;

	const float decayRate = 0.9f;

public:
	std::vector<float> GetCost(std::vector<float> expectedOutput);
	void BackPropagation(std::vector<float> costs, float learningRate);
	void CalculateOutput(bool useSoftmax = false);

	void SetValues(const std::vector<std::vector<float>>& values);

	std::vector<std::vector<float>> GetValues();

	void SetInput(std::vector<float> inputValues);

	const std::vector<Nodes*>& GetOutput() { return layers.back()->GetNodes(); }

	std::vector<Layers*> GetLayers() { return layers; };

//	void RandomInitWeights();

	NeuralNetwork(std::vector<int> layerSizes);
	NeuralNetwork(std::string fileName);
	NeuralNetwork(std::vector<Layers*> layers);
	~NeuralNetwork() {
		for (Layers* layer : layers) {
			delete layer;
		}
	}
	
	std::vector<std::vector<std::vector<float>>> GetWeights();
	std::vector<std::vector<float>> GetBiases();

	void SetWeights(const std::vector<std::vector<std::vector<float>>>& weights);
	void SetNodes(std::vector<Layers*>& nodes);
	void SetBiases(std::vector<std::vector<float>> bias);

	static void SetTargetVec(std::vector<float>& vec, int index);

	void SaveData(std::string fileName);
};

