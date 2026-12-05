#pragma once

#include <vector>
#include <cstdlib>


#include "Math.h"
#include <unordered_map>

class Nodes
{
	struct WeightedNodes {
		Nodes* node;
		float weight;
		float velocityWeight = 0.f;
	};

	float velocityBias = 0.f;


	std::vector<WeightedNodes> nodes;
	std::vector<WeightedNodes> originalNodes;

	float value;
	float error;

	void InitWeights(float numWeights);

	std::unordered_map<Nodes*, int> nodeIndex;

	float bias;

public:

	enum class DerivativeType {
		Sigmoid,
		ReLU,
		Softmax
	};

	float UnitError(const float& weightError, DerivativeType derivativeType);
	void CalculateValue(DerivativeType derivativeType);

	void UpdateWeights(const float& learnRate, const float momentum = 0.9f);

	//void UpdateWeights(float learnRate, float momentum = 0.8f);
	float GetValue() const { return value; }
	void SetValue(const float& value) { this->value = value; }

	void AddNodeToIndex(Nodes* node, int index) {
		nodeIndex[node] = index;
	}

	std::unordered_map<Nodes*, int> GetNodeIndex() const { return nodeIndex; }

	const std::vector<WeightedNodes>& GetNodes() { return nodes; }
	std::vector<WeightedNodes>& GetModifiableNodes() { return nodes; };

	float GetError() const { return error; }
	void SetError(float error) { this->error = error; }

	float GetBias() const { return bias; }
	void SetBias(const float& bias) { this->bias = bias; }

	//void SetMomentum(float momentum) { this->momentum = momentum; };

	const std::vector<WeightedNodes>& GetOriginalNodes() const { return originalNodes; }

	Nodes(std::vector<Nodes*> inputNodes);
	Nodes(std::vector<Nodes*> inputNodes, std::vector<float> weights, float bias);
	Nodes();
	Nodes(Nodes* copyNode, std::vector<Nodes*> inputNodes);
};

