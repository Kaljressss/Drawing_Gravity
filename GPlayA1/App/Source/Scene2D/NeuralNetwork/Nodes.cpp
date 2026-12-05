#include "Nodes.h"

float Nodes::UnitError(const float& weightError, DerivativeType derivativeType)
{
    switch (derivativeType) {
        case DerivativeType::Sigmoid:
            error = Math::SigmoidDerivative(value) * weightError;
            break;
        case DerivativeType::ReLU:
            error = Math::ReLUDerivative(value) * weightError;
            break;
    }
    return error;
}

void Nodes::CalculateValue(DerivativeType derivativeType)
{
    value = 0.0f;
    for (size_t i = 0; i < nodes.size(); ++i)
    {
        value += nodes[i].node->GetValue() * nodes[i].weight;
    }
	value += bias;
	switch (derivativeType) {
        case DerivativeType::Sigmoid:
            value = Math::Sigmoid(value);
            break;
        case DerivativeType::ReLU:
            value = Math::ReLU(value);
            break;
    }
}

void Nodes::UpdateWeights(const float& learnRate, const float momentum)
{
	originalNodes = nodes;
    for (WeightedNodes& weightedNode : nodes)
    {
        float grad = weightedNode.node->GetValue() * (error);
       // weightedNode.weight += grad * learnRate;
        weightedNode.velocityWeight = momentum * (weightedNode.velocityWeight) + learnRate * grad;
		//weightedNode.velocityWeight = momentum * (weightedNode.velocityWeight) + (1 - momentum) * learnRate * grad;
        weightedNode.weight += weightedNode.velocityWeight;
       
        //weightedNode.weight -= weightedNode.velocityWeight;
		//weightedNode.weight += weightedNode.velocityWeight;
        //weightedNode.velocityWeight = weightedNode.velocityWeight * momentum + error * grad * learnRate * (1 - ;
	}
	//bias += (error) * learnRate;
    
	//velocityBias = error * learnRate * (1 - momentum) + momentum * velocityBias;
    velocityBias = error * learnRate + momentum * velocityBias;
    bias += velocityBias;
   
	//bias += velocityBias;
}

Nodes::Nodes(std::vector<Nodes*> inputNodes)
{
    for (Nodes* inputNode : inputNodes)
    {
        nodes.push_back({ inputNode, 0.0f });
		inputNode->AddNodeToIndex(this, nodes.size() - 1);
	}
	InitWeights(inputNodes.size());
    bias = 0.f;
    originalNodes = nodes;
}

Nodes::Nodes(std::vector<Nodes*> inputNodes, std::vector<float> weights, float bias)
{
    if (weights.size() != inputNodes.size()) {
        return;
	}
	this->bias = bias;
    for (size_t i = 0; i < inputNodes.size(); ++i)
    {
        nodes.push_back({ inputNodes[i], weights[i] });
        inputNodes[i]->AddNodeToIndex(this, nodes.size() - 1);
	}
    originalNodes = nodes;
}

Nodes::Nodes()
{
    error = 0.f;
	value = 0.f;
    bias = 0.f;

}

Nodes::Nodes(Nodes* copyNode, std::vector<Nodes*> inputNodes)
{
    std::vector<float> weights;

    for (const WeightedNodes& node : copyNode->GetNodes()) {
        weights.push_back(node.weight);
    }

    if (weights.size() != inputNodes.size()) {
        return;
    }
    this->bias = copyNode->GetBias();
    for (size_t i = 0; i < inputNodes.size(); ++i)
    {
        nodes.push_back({ inputNodes[i], weights[i] });
        inputNodes[i]->AddNodeToIndex(this, nodes.size() - 1);
    }
    originalNodes = nodes;
   // Nodes(inputNodes, weights, copyNode->GetBias());
    //error = copyNode->GetError();
    //bias = copyNode->GetBias();
    //value = copyNode->GetValue();
    ////nodes = copyNode->GetNodes();
    //for (size_t i = 0; i < inputNodes.size(); ++i)
    //{
    //    nodes.push_back({ inputNodes[i], weights[i] });
    //    inputNodes[i]->AddNodeToIndex(this, nodes.size() - 1);
    //}
}

void Nodes::InitWeights(float numWeights)
{
  //  nodes.clear();
    for (size_t i = 0; i < numWeights; ++i)
    {
        nodes[i].weight = (static_cast<float>(rand()) / RAND_MAX * 2.f - 1.f) * std::sqrt(2.0f / numWeights);
	}

}
