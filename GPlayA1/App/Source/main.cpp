/**
 main.cpp
 @brief This file contains the main function for this project
 */
#include "Application.h"

// Include GLM
#include <includes/glm.hpp>
#include <includes/gtc/matrix_transform.hpp>
#include <includes/gtc/type_ptr.hpp>

#include <iostream> 
#include <crtdbg.h>

#include <iostream>

#include "../App/Source/Scene2D/NeuralNetwork/ParseNPY.h"
#include "../App/Source/Scene2D/NeuralNetwork/NeuralNetwork.h"

#include <random>
#include <algorithm>

#include <cstdlib>
#include <ctime>
#include <utility>

#include <threads.h>
#include <mutex>

#include "../App/Source/Scene2D/Threads/ThreadPool.h"


/**
 @brief This function is the main function which is called by the operating system when you run the executables
 @return This function returns the error codes
 */


struct TotalNodes {
	std::vector<std::vector<float>> biases;
	std::vector<std::vector<std::vector<float>>> weights;
	std::mutex mtx;
};
//
struct ValueResult {
	std::vector<std::vector<float>> values;
	std::vector<float> costs;
	std::mutex mtx;
};


void GetCost(TotalNodes& currNodes, ValueResult& values, NeuralNetwork* network, std::pair<int, std::vector<float>>& samples, float& costAvg) {
//	NeuralNetwork* tempNetwork = new NeuralNetwork(network->GetLayers());

	std::vector<float> targetVec(4);
	NeuralNetwork::SetTargetVec(targetVec, samples.first);

	network->SetInput(samples.second);
	network->CalculateOutput(true);

	std::vector<float> costs = network->GetCost(targetVec);

	network->BackPropagation(costs, 0.001f);

	std::vector<std::vector<std::vector<float>>> weights = network->GetWeights();
	std::vector<std::vector<float>>  biases = network->GetBiases();


	std::vector<std::vector<float>> tempValues = network->GetValues();
	{
		std::lock_guard<std::mutex> lock(currNodes.mtx);


		for (int i = 0; i < network->GetLayers().size(); ++i) {
			for (int f = 0; f < network->GetLayers()[i]->GetNodes().size(); ++f) {
				currNodes.biases[i][f] += biases[i][f];
				for (int j = 0; j < network->GetLayers()[i]->GetNodes()[f]->GetNodes().size(); ++j) {
					currNodes.weights[i][f][j] += weights[i][f][j];
				}
			}
		}

		for (int i = 0; i < costs.size(); ++i) {
			costAvg += fabs(costs[i]);
		}

	}

	{
		std::lock_guard<std::mutex> lock(values.mtx);
		
		for (size_t i = 0; i < tempValues.size(); ++i) {
			for (size_t f = 0; f < tempValues[i].size(); ++f) {
				values.values[i][f] += tempValues[i][f];
			}
		}
		for (size_t i = 0; i < costs.size(); ++i) {
			values.costs[i] += costs[i];
		}
	}
}


void Training(NeuralNetwork* network, int iterationAmt, int batchSize) {
	//std::vector<std::vector<std::vector<float>>> persDrawings(4);



	std::vector<float> targetWord;

	std::vector<std::vector<uint8_t>> bottleCapDrawings = LoadNpy("bottlecap.npy");
	std::vector<std::vector<uint8_t>> axeDrawings = LoadNpy("axe.npy");
	std::vector<std::vector<uint8_t>> breadDrawings = LoadNpy("bread.npy");
	std::vector<std::vector<uint8_t>> doorDrawings = LoadNpy("door.npy");


	struct DataInput {
		int targetIndex;
		std::vector<std::vector<float>> drawings;
	};

	std::vector<DataInput> allDrawings;

	std::vector<std::vector<float>> translatedDrawings;
	for (std::vector<uint8_t> drawing : bottleCapDrawings) {
		std::vector<float> newDrawing;
		for (uint8_t value : drawing) {
			float floatVal = static_cast<float>(value) / 255.f;
			newDrawing.push_back(floatVal);
		}
		translatedDrawings.push_back(newDrawing);
	}
	allDrawings.push_back(DataInput{ 0, std::move(translatedDrawings) });

	translatedDrawings.clear();
	for (std::vector<uint8_t> drawing : axeDrawings) {
		std::vector<float> newDrawing;
		for (uint8_t value : drawing) {
			float floatVal = static_cast<float>(value) / 255.f;
			newDrawing.push_back(floatVal);
		}
		translatedDrawings.push_back(newDrawing);
	}
	allDrawings.push_back(DataInput{ 1, std::move(translatedDrawings) });

	translatedDrawings.clear();
	for (std::vector<uint8_t> drawing : breadDrawings) {
		std::vector<float> newDrawing;
		for (uint8_t value : drawing) {
			float floatVal = static_cast<float>(value) / 255.f;
			newDrawing.push_back(floatVal);
		}
		translatedDrawings.push_back(newDrawing);
	}
	allDrawings.push_back(DataInput{ 2, std::move(translatedDrawings) });

	translatedDrawings.clear();
	for (std::vector<uint8_t> drawing : doorDrawings) {
		std::vector<float> newDrawing;
		for (uint8_t value : drawing) {
			float floatVal = static_cast<float>(value) / 255.f;
			newDrawing.push_back(floatVal);
		}
		translatedDrawings.push_back(newDrawing);
	}
	allDrawings.push_back(DataInput{ 3, std::move(translatedDrawings) });

	std::vector<std::pair<int, std::vector<float>>> SampleSize;

	for (int i = 0; i < 20000; ++i) {
		int typeIndex = i % 4;
		int classIndex = i / 4;
		SampleSize.push_back(std::pair<int, std::vector<float>>{ typeIndex, allDrawings[typeIndex].drawings[classIndex] });
	}

	std::random_device rd;

	std::mt19937 g(rd());

	std::shuffle(SampleSize.begin(), SampleSize.end(), g);

	float fullCost = 0.f;



	//const int iterationAmt = 1200;
	//const int batchSize = 16;

	//std::vector<std::thread> threadPool(batchSize);

	std::vector<NeuralNetwork*> networks(batchSize);

	for (int i = 0; i < batchSize; ++i) {
		networks[i] = new NeuralNetwork(network->GetLayers());
	}


	ThreadPool* threadPool = new ThreadPool(batchSize);

	for (int i = 0; i < iterationAmt; ++i) {
		//std::vector<float> totalCost { 0.f, 0.f, 0.f, 0.f };
		fullCost = 0.f;

		TotalNodes totalNodes;

		totalNodes.biases.resize(network->GetLayers().size());
		totalNodes.weights.resize(network->GetLayers().size());

		for (int i = 0; i < network->GetLayers().size(); ++i) {
			//totalNodes.biases.reserve(network->GetLayers()[i]->GetNodes().size());
			//totalNodes.weights.resize(network->GetLayers()[i]->GetNodes().size());
			std::vector<float> bias(network->GetLayers()[i]->GetNodes().size());
			std::vector<std::vector<float>> weights(network->GetLayers()[i]->GetNodes().size());
			for (int f = 0; f < network->GetLayers()[i]->GetNodes().size(); ++f) {
				bias[f] = 0.f;
				std::vector<float> layerWeights(network->GetLayers()[i]->GetNodes()[f]->GetNodes().size());
				for (int j = 0; j < network->GetLayers()[i]->GetNodes()[f]->GetNodes().size(); ++j) {
					layerWeights[j] = (0.f);
				}
				weights[f] = (layerWeights);
			}
			totalNodes.biases[i] = (bias);
			totalNodes.weights[i] = (weights);

		}

		ValueResult totalVals;

		for (int i = 0; i < network->GetOutput().size(); ++i) {
			totalVals.costs.push_back(0.f);
		}

		totalVals.values.reserve(network->GetLayers().size());
		for (int i = 0; i < network->GetLayers().size(); ++i) {
			std::vector<float> vals(network->GetLayers()[i]->GetNodes().size());
			for (int f = 0; f < network->GetLayers()[i]->GetNodes().size(); ++f) {
				vals[f] = 0.f;
			}
			totalVals.values.push_back(vals);
		}

		for (int f = 0; f < batchSize; ++f) {
			threadPool->AddTask([&, f] { GetCost(totalNodes, totalVals, networks[f], SampleSize[(i * batchSize + f) % SampleSize.size()], fullCost); });
			//threads.emplace_back(GetCost, std::ref(totalCost), std::ref(totalVals), networks[f], std::ref(SampleSize[i * batchSize + f]), std::ref(fullCost));



			//std::vector<float> targetVec(4);
			//NeuralNetwork::SetTargetVec(targetVec, SampleSize[i * 10 + f].first);
			////std::cout << SampleSize[randIndex].first << '\n';
			//network->SetInput(SampleSize[f].second);
			//network->CalculateOutput(true);
			//std::vector<float> cost;
			//cost = network->GetCost(targetVec);

			//for (size_t i = 0; i < cost.size(); ++i) {
			//	totalCost[i] += cost[i];
			//	fullCost += fabs(cost[i]);
			//		
			//}
			//std::cout << SampleSize[f].first << '\n';
		}
		//		std::cout << "Hardware threads: " << std::thread::hardware_concurrency() << '\n';

		threadPool->FinishThreads();

		for (size_t i = 0; i < totalNodes.biases.size(); ++i) {
			for (size_t f = 0; f < totalNodes.biases[i].size(); ++f) {
				totalNodes.biases[i][f] /= batchSize;
				for (size_t j = 0; j < totalNodes.weights[i][f].size(); ++j) {
					totalNodes.weights[i][f][j] /= batchSize;
				}
			}
		}

		for (size_t i = 0; i < totalVals.values.size(); ++i) {
			for (size_t f = 0; f < totalVals.values[i].size(); ++f) {
				totalVals.values[i][f] /= batchSize;
			}
		}

		for (size_t i = 0; i < totalVals.costs.size(); ++i) {
			totalVals.costs[i] /= batchSize;
		}

		network->SetValues(totalVals.values);
		//network->BackPropagation(totalVals.costs, 0.03f);


		fullCost /= batchSize;




		std::cout << i << '\n';
		std::cout << "cost " << fullCost << '\n';
		network->SetWeights(totalNodes.weights);
		network->SetBiases(totalNodes.biases);
		std::vector<Layers*> networkLayers = network->GetLayers();


		for (int f = 0; f < networks.size(); ++f) {
			threadPool->AddTask([&, f] {       // capture f by value
				networks[f]->SetNodes(networkLayers);
				});
		}
		threadPool->FinishThreads();

		if (std::isnan(fullCost))
			break;




	}
	network->SaveData("test");
	threadPool->Stop();
}


int main(void)
{
	srand(time(0));

	std::string learn;
	//std::cin >> learn;

	if (true) {
		Application* pApp = Application::GetInstance();
		// if the application is initialised properly, then run it
		if (pApp->Init() == true)
		{
			// Run the Application instance
			pApp->Run();

			// Destroy the Application instance, just to be sure
			pApp->Destroy();

			// Set the Application handler to NULL
			pApp = NULL;

			std::cout << _CrtDumpMemoryLeaks();
			// Return 0 since the application successfully ran
			return 0;

		}
	}
	else if (learn == "r") {
		NeuralNetwork* network = new NeuralNetwork("test");

		std::vector<std::vector<uint8_t>> bottleCapDrawings = LoadNpy("bottlecap.npy");
		std::vector<std::vector<uint8_t>> axeDrawings = LoadNpy("axe.npy");
		std::vector<std::vector<uint8_t>> breadDrawings = LoadNpy("bread.npy");
		std::vector<std::vector<uint8_t>> doorDrawings = LoadNpy("door.npy");


		struct DataInput {
			int targetIndex;
			std::vector<std::vector<float>> drawings;
		};

		std::vector<DataInput> allDrawings;

		std::vector<std::vector<float>> translatedDrawings;
		for (std::vector<uint8_t> drawing : bottleCapDrawings) {
			std::vector<float> newDrawing;
			for (uint8_t value : drawing) {
				float floatVal = static_cast<float>(value) / 255.f;
				newDrawing.push_back(floatVal);
			}
			translatedDrawings.push_back(newDrawing);
		}
		allDrawings.push_back(DataInput{ 0, translatedDrawings });

		translatedDrawings.clear();
		for (std::vector<uint8_t> drawing : axeDrawings) {
			std::vector<float> newDrawing;
			for (uint8_t value : drawing) {
				float floatVal = static_cast<float>(value) / 255.f;
				//value /= 255.f;
				newDrawing.push_back(floatVal);
			}
			translatedDrawings.push_back(newDrawing);
		}
		allDrawings.push_back(DataInput{ 1, translatedDrawings });

		translatedDrawings.clear();
		for (std::vector<uint8_t> drawing : breadDrawings) {
			std::vector<float> newDrawing;
			for (uint8_t value : drawing) {
				float floatVal = static_cast<float>(value) / 255.f;
				newDrawing.push_back(floatVal);
			}
			translatedDrawings.push_back(newDrawing);
		}
		allDrawings.push_back(DataInput{ 2, translatedDrawings });

		translatedDrawings.clear();
		for (std::vector<uint8_t> drawing : doorDrawings) {
			std::vector<float> newDrawing;
			for (uint8_t value : drawing) {
				float floatVal = static_cast<float>(value) / 255.f;
				//value /= 255.f;
				newDrawing.push_back(floatVal);
			}
			translatedDrawings.push_back(newDrawing);
		}
		allDrawings.push_back(DataInput{ 3, translatedDrawings });

		int amtCorrect = 0;


		for (int i = 0; i < 1000; ++i) {

			int typeIndex = rand() % allDrawings.size();

			//if (typeIndex == 0)
			//	std::cout << "bottlecap \n";
			//if (typeIndex == 1)
			//	std::cout << "axe \n";
			//if (typeIndex == 2)
			//	std::cout << "bread \n";
			//if (typeIndex == 3)
			//	std::cout << "door \n";
			int drawingIndex = rand() % allDrawings[typeIndex].drawings.size();

			network->SetInput(allDrawings[typeIndex].drawings[drawingIndex]);
			network->CalculateOutput(true);

			int selectedIndex = 0;
			float selectedValue = 0.f;

			for (int i = 0; i < network->GetOutput().size(); ++i) {
				if (network->GetOutput()[i]->GetValue() > selectedValue) {
					selectedIndex = i;
					selectedValue = network->GetOutput()[i]->GetValue();
				}
			}


			//if (selectedIndex == 0)
			//	std::cout << "bottlecap \n";
			//if (selectedIndex == 1)
			//	std::cout << "axe \n";
			//if (selectedIndex == 2)
			//	std::cout << "bread \n";
			//if (selectedIndex == 3)
			//	std::cout << "door \n";
			if (selectedIndex == typeIndex)
				amtCorrect++;
		}
		std::cout << "amt correct " << amtCorrect << '\n';

	}
	else if (learn == "t") {
		NeuralNetwork* network = new NeuralNetwork(std::vector<int>{ 784, 256, 128, 64, 4});
		//to be removed after training
		Training(network, 1800, 16);
	}
	else if (learn == "j") {
		NeuralNetwork* network = new NeuralNetwork("test");
		Training(network, 600, 16);
	}
	

	// Return 1 if the application failed to run
	return 1;
}
