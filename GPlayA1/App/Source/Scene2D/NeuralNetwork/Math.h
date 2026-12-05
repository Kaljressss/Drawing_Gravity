#ifndef NEURAL_MATH_H
#define NEURAL_MATH_H


#include <cmath>
#include <vector>


class Math
{
public:
	static float Sigmoid(float x)
	{
		return 1.0f / (1.0f + std::exp(-x));
	}
	static float SigmoidDerivative(float sigmoid) {
		return sigmoid * (1.0f - sigmoid);
	}
	static float ReLU(float x) {
		return x < 0.0f ? 0.01f * x : x; //leaky relu
	}
	static float ReLUDerivative(float x) {
		return x > 0.0f ? 1.0f : 0.01f; //leaky relu derivative
	}
	static float Softmax(float x, std::vector<float> totalVal) {
		float sumExp = 0.0f;
		for (float val : totalVal) {
			sumExp += std::exp(val);
		}
		return std::exp(x) / sumExp; // Simplified for 2 classes
	}
	static float Mult(float x, std::vector<float>& mat) {
		for (int i = 0; i < mat.size(); ++i) {
			mat[i] *= x;
		}
	}
};

#endif
