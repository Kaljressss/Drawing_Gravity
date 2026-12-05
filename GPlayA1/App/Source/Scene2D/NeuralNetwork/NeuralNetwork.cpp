#include "NeuralNetwork.h"
#include <iostream>
#include <cmath>

std::vector<float> NeuralNetwork::GetCost(std::vector<float> expectedOutput)
{
	
	float cost = 0.f;

	std::vector<Nodes*> outputNodes = layers.back()->GetNodes();

	std::vector<float> costs;
	if (expectedOutput.size() != outputNodes.size()) {
		std::cout << "Expected output size does not match output layer size." << std::endl;
		return costs; //not same size
	}
	
	for (int i = 0; i < expectedOutput.size(); ++i) {
		float outputValue = outputNodes[i]->GetValue();
		cost = expectedOutput[i] - outputValue;
		costs.push_back(cost);
	}

	return costs;
}

void NeuralNetwork::BackPropagation(std::vector<float> costs, float learningRate)
{

	Layers* outputLayer = layers.back();

	if (costs.size() != outputLayer->GetNodes().size()) {
		std::cout << "Cost size does not match output layer size." << std::endl;
		return;
	}

	for (int i = 0; i < costs.size(); ++i) {
		if (std::isnan(costs[i]))
			return;
		if (abs(costs[i]) > 1e-8f)
			break;

		if (i == costs.size() - 1)
			return;

	}

	for (int i = 0; i < costs.size(); ++i) {
		outputLayer->GetNodes()[i]->SetError(costs[i]);
		//outputLayer->GetNodes()[i]->SetMomentum(momentum[i] * 1);
	}
	Layers* currLayer = layers[layers.size() - 1];
	struct WeightError {
		float weight;
		float error;
	};
	for (int i = 0; i < layers.size() - 1; ++i) {

		for (Nodes* node : currLayer->GetNodes()) {
			float totalError = 0.f;
			if (currLayer->GetNextLayer() != nullptr) {

				std::vector<WeightError> weightErrors;
				for (Nodes* nextNode : currLayer->GetNextLayer()->GetNodes()) {
				//	weightErrors.push_back({ nextNode->GetNodes()[node->GetNodeIndex()[nextNode]].weight, nextNode->GetError()});
					totalError += nextNode->GetOriginalNodes()[node->GetNodeIndex()[nextNode]].weight * nextNode->GetError();
				}
				node->UnitError(totalError, Nodes::DerivativeType::ReLU);
	//			for (WeightError weightError : weightErrors) {
	//				totalError += weightError.weight * weightError.error;
	///*				std::cout << "Error: " << weightError.error << std::endl;
	//				std::cout << "Weight: " << weightError.weight << std::endl;*/
	//			}
			//	std::cout << "Total Error: " << totalError << std::endl;
				
			}
			node->UpdateWeights(learningRate);

		}
		currLayer = currLayer->GetPrevLayer();
	}

}

void NeuralNetwork::CalculateOutput(bool useSoftmax)
{

	for (size_t i = 1; i < layers.size(); ++i) {
		if (i == 0)
			continue;
		std::vector<Nodes*> nodes = layers[i]->GetNodes();
		for (Nodes* node : nodes) {
			node->CalculateValue(i < layers.size() - 1 ? Nodes::DerivativeType::ReLU : (useSoftmax ? Nodes::DerivativeType::Softmax : Nodes::DerivativeType::Sigmoid)); //if not output layer use ReLU, else use sigmoid
		}
	}
	if (useSoftmax) {
		std::vector<Nodes*> outputNodes = layers.back()->GetNodes();
		std::vector<float> totalVal;
		for (Nodes* node : outputNodes) {
			totalVal.push_back(node->GetValue());
		}
		for (Nodes* node : outputNodes) {
			node->SetValue(Math::Softmax(node->GetValue(), totalVal));
		}
	}
}

void NeuralNetwork::SetValues(const std::vector<std::vector<float>>& values)
{
	if (layers.size() < 0 || values.size() != layers.size() || values[0].size() != layers[0]->GetNodes().size())
		return;

	for (int i = 0; i < layers.size(); ++i) {
		for (int f = 0; f < layers[i]->GetNodes().size(); ++f) {
			layers[i]->GetNodes()[f]->SetValue(values[i][f]);
		}
	}
}

std::vector<std::vector<float>> NeuralNetwork::GetValues()
{
	std::vector<std::vector<float>> values;
	values.reserve(layers.size());

	for (Layers* layer : layers) {
		std::vector<Nodes*> nodes = layer->GetNodes();
		std::vector<float> valueLayer;
		valueLayer.reserve(nodes.size());

		for (Nodes* node : nodes) {
			valueLayer.push_back(node->GetValue());
		}
		values.push_back(valueLayer);
	}

	return values;
}

void NeuralNetwork::SetInput(std::vector<float> inputValues)
{
	if (inputValues.size() != layers[0]->GetNodes().size())
		return;
	for (size_t i = 0; i < layers[0]->GetNodes().size(); ++i) {
		layers[0]->GetNodes()[i]->SetValue(inputValues[i]);
	}
}

//void NeuralNetwork::RandomInitWeights()
//{
//	for (Layers* layer : layers) {
//		for (Nodes* node : layer->GetNodes()) {
//			node->InitWeights(node->GetNodes().size());
//		}
//	}
//}

NeuralNetwork::NeuralNetwork(std::vector<int> layerSizes)
{
	if (layerSizes.empty())
		return;

	for (int i = 0; i < layerSizes.size(); ++i) {
		if (i == 0)
			layers.push_back(new Layers(layerSizes[i]));
		else 
			layers.push_back(new Layers(layers[i - 1], layerSizes[i]));

	}

}

NeuralNetwork::NeuralNetwork(std::string fileName)
{
	std::ifstream file("../App/Source/Scene2D/NeuralNetwork/json/" + fileName + ".json");
	if (!file)
		std::cout << "rah \n";
	nlohmann::json data = nlohmann::json::parse(file);
	Layers* prevLayer = nullptr;
	for (int i = 0; i < data.size(); ++i) {
		nlohmann::json layerData = data[i];
		std::vector<Nodes*> layerNodes;
		for (int f = 0; f < layerData.size(); ++f) {

			Nodes* node;
			if (i != 0) {
				
				std::vector<float> weights;

				for (int w = 0; w < layerData[f]["weights"].size(); ++w) {
					weights.push_back(layerData[f]["weights"][w]);
				}
				node = new Nodes(layers[i - 1]->GetNodes(), weights, layerData[f]["bias"]);
			}
			else {
				node = new Nodes();
				node->SetBias(layerData[f]["bias"]);
			}
			layerNodes.push_back(node);
		}
		Layers* layer = new Layers(layerNodes, prevLayer);
		layers.push_back(layer);
		prevLayer = layer;
	}
}

NeuralNetwork::NeuralNetwork(std::vector<Layers*> layers) {
	this->layers.reserve(layers.size());

	for (int i = 0; i < layers.size(); ++i) {
		this->layers.push_back(new Layers(layers[i], (i > 0) ? this->layers[i - 1] : nullptr));
		if (i > 0)
			this->layers[i - 1]->SetNextLayer(this->layers[i]);
	}
}

std::vector<std::vector<std::vector<float>>> NeuralNetwork::GetWeights()
{
	std::vector<std::vector<std::vector<float>>> weights;
	for (int i = 0; i < layers.size(); ++i) {
		std::vector<std::vector<float>> weightLayers(layers[i]->GetNodes().size());
		for (int f = 0; f < layers[i]->GetNodes().size(); ++f) {
			std::vector<float> nodes(layers[i]->GetNodes()[f]->GetNodes().size());
			for (int j = 0; j < layers[i]->GetNodes()[f]->GetNodes().size(); ++j)
				nodes[j] = layers[i]->GetNodes()[f]->GetNodes()[j].weight;
			weightLayers[f] = nodes;
		}
		weights.push_back(weightLayers);
	}
	return weights;
}

std::vector<std::vector<float>> NeuralNetwork::GetBiases()
{
	std::vector<std::vector<float>> biases;
	for (int i = 0; i < layers.size(); ++i) {
		std::vector<float> biasLayers(layers[i]->GetNodes().size());
		for (int f = 0; f < layers[i]->GetNodes().size(); ++f) {
			biasLayers[f] = layers[i]->GetNodes()[f]->GetBias();
		}
		biases.push_back(biasLayers);
	}
	return biases;
}

void NeuralNetwork::SetWeights(const std::vector<std::vector<std::vector<float>>>& weights)
{
	if (weights.size() <= 0 || weights.size() != layers.size() || weights[0].size() != layers[0]->GetNodes().size() || weights[0][0].size() != layers[0]->GetNodes()[0]->GetNodes().size())
		return;

	for (int i = 0; i < weights.size(); ++i) {
		for (int f = 0; f < weights[i].size(); ++f) {
			for (int j = 0; j < weights[i][f].size(); ++j) {
				layers[i]->GetNodes()[f]->GetModifiableNodes()[j].weight = weights[i][f][j];
			}
		}
	}
}

void NeuralNetwork::SetNodes(std::vector<Layers*>& copyLayers)
{
	if (copyLayers.size() != layers.size()) {
		bool r = true;
		return;
	}

	for (int i = 0; i < copyLayers.size(); ++i) {
		if (copyLayers[i]->GetNodes().size() != layers[i]->GetNodes().size()) {
			return;
		}
			
		for (int f = 0; f < copyLayers[i]->GetNodes().size(); ++f) {
			layers[i]->GetNodes()[f]->SetBias(copyLayers[i]->GetNodes()[f]->GetBias());

			for (int j = 0; j < copyLayers[i]->GetNodes()[f]->GetNodes().size(); ++j) {
				layers[i]->GetNodes()[f]->GetModifiableNodes()[j].weight = copyLayers[i]->GetNodes()[f]->GetNodes()[j].weight;
			}
		}
	}
}

void NeuralNetwork::SetBiases(std::vector<std::vector<float>> bias)
{
	for (int i = 0; i < bias.size(); ++i) {
		for (int f = 0; f < bias[i].size(); ++f) {
			layers[i]->GetNodes()[f]->SetBias(bias[i][f]);
		}
	}
}

void NeuralNetwork::SetTargetVec(std::vector<float>& vec, int index)
{
	for (size_t i = 0; i < vec.size(); ++i) {
		vec[i] = 0.f;
	}
	vec[index] = 1.f;
}

void NeuralNetwork::SaveData(std::string fileName)
{
	nlohmann::json json;
	for (size_t i = 0; i < layers.size(); ++i) {
		std::vector<Nodes*> nodes = layers[i]->GetNodes();
		for (size_t f = 0; f < nodes.size(); ++f) {
			std::vector<float> weights;
			for (size_t w = 0; w < nodes[f]->GetNodes().size(); ++w) {
				json[i][f]["weights"][w] = nodes[f]->GetNodes()[w].weight;
			}
			json[i][f]["bias"] = nodes[f]->GetBias();
		}
	}
	std::string filestr = json.dump(4);
	std::ofstream file("../App/Source/Scene2D/NeuralNetwork/json/" + fileName + ".json");

	file << filestr << std::endl;
}
