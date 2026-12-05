#pragma once

#include <vector>
#include "Nodes.h"

class Layers
{
private:
	std::vector<Nodes*> nodes;
	Layers* prevLayer;
	Layers* nextLayer;

public:
	const std::vector<Nodes*>& GetNodes() { return nodes; }

	Layers* GetPrevLayer() { return prevLayer; };
	Layers* GetNextLayer() { return nextLayer; };

	void SetNextLayer(Layers* nextLayer) { this->nextLayer = nextLayer; };

	Layers(int numNodes) {
		prevLayer = nullptr;
		nextLayer = nullptr;
		for (size_t i = 0; i < numNodes; ++i) {
			nodes.push_back(new Nodes());
		}
	};
	Layers(Layers* prevLayer, int numNodes) {
		this->prevLayer = prevLayer;
		nextLayer = nullptr;
		prevLayer->SetNextLayer(this);
		for (size_t i = 0; i < numNodes; ++i) {
			nodes.push_back(new Nodes(prevLayer->nodes));
		}
		
	};

	Layers(std::vector<Nodes*> nodes, Layers* prevLayer) {
		this->nodes = nodes;
		this->prevLayer = prevLayer;
		nextLayer = nullptr;
		if (prevLayer != nullptr) {
			prevLayer->SetNextLayer(this);
		}
	};

	Layers(Layers* copyLayer, Layers* prevLayer = nullptr) {
		for (int i = 0; i < copyLayer->GetNodes().size(); ++i) {
			this->prevLayer = prevLayer;
			if (prevLayer != nullptr)
				prevLayer->SetNextLayer(this);
			nextLayer = nullptr;
			nodes.push_back(new Nodes(copyLayer->GetNodes()[i], (prevLayer == nullptr) ? std::vector<Nodes*>{} : prevLayer->GetNodes()));
		}
		
	}

	~Layers() {
		for (Nodes* node : nodes) {
			delete node;
		}
	}
};

