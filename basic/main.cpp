#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <cstdio>
#include <cstdlib>

struct Neuron
{
	std::vector<double> w;
	double b = 0.0;

	Neuron(int inputs) : w(inputs, 0.0), b(0.0){}
};

void SaveW(Neuron n, unsigned int number) {

	std::string filepath = "../weight2/Neuron(" + std::to_string(number) + ").txt";
	FILE* file = fopen(filepath.c_str(), "w");
	fprintf(file, "%lf %lf %lf", n.w[0], n.w[1], n.b);
}

std::vector<Neuron> LoadNeurons()
{
	std::vector<Neuron> neurons;
	neurons.reserve(3);

	for (int i = 0; i < 3;i++) {
		std::string filepath = "../weight/neuron(" + std::to_string(i) + ").txt";
		FILE* file = fopen(filepath.c_str(), "r");
		if (file == NULL) {
			printf("file load error");
			exit(23);
		}
		Neuron n(2);
		for (int a = 0; a < 2; a++)
		{
			fscanf(file, "%lf", &n.w[a]);
			printf("%lf ", n.w[a]);
		}
		fscanf(file, "%lf", &n.b);
		printf("%lf\n", n.b);
		fclose(file);
		neurons.push_back(std::move(n));
	}
	return neurons;
}

double WorkNeuron(Neuron n, std::vector<double> input) {

	double summ = 0.0;
	for (int i = 0; i < n.w.size(); i++) {
		summ += (n.w[i] * input[i]);
	}
	summ += n.b;
	summ = (1 / (1 + std::exp(-summ)));
	printf("%lf\n", summ);
	return summ;
}	

int main() {

	int correct;
	double h[2], delta[3], grad_w[3][2], grad_b[3];
	double lr = 0.3;


	std::vector<Neuron> neurons = LoadNeurons();
	int O = 0;
	while (O<20000) {
		//std::cout << "enter inputs\n";
		int input1 = rand()% 2, input2 = rand() % 2;
		//std::cin >> input1 >> input2;
		printf("%d %d\n", input1, input2);
		

		std::vector<double> inputs{ static_cast<double>(input1), static_cast<double>(input2) };
		std::vector<double> hidden{ WorkNeuron(neurons[0], inputs), WorkNeuron(neurons[1], inputs) };

		double out = WorkNeuron(neurons[2], hidden);
		int pred = (out > 0.5) ? 1 : 0;

		printf("%d\n", pred);

		if (input1 == 1) {
			if (input2 == 1) {
				correct = 0;
			}
			else
			{
				correct = 1;
			}
		}
		else if (input1 == 0) {
			if (input2 == 0) {
				correct = 0;
			}
			else
			{
				correct = 1;
			}
		}

		h[0] = hidden[0], h[1] = hidden[1];

		
		delta[2] = (correct - out) * out * (1 - out);
		grad_w[2][0] = delta[2] * h[0];
		grad_w[2][1] = delta[2] * h[1];
		grad_b[2] = delta[2];

		for (int i = 0; i < 2; i++) {
			delta[i] = (delta[2] * neurons[2].w[i]) * hidden[i] * (1 - hidden[i]);
			grad_b[i] = delta[i];
			for (int a = 0; a < 2; a++) {
				grad_w[i][a] = delta[i] * inputs[a];
			}
		}
		
		neurons[2].w[0] += lr * grad_w[2][0];
		neurons[2].w[1] += lr * grad_w[2][1];
		neurons[2].b += lr * grad_b[2];
		
		for (int i = 0; i < 2; i++) {
			neurons[i].b += lr * grad_b[i];
			for (int a = 0; a < 2; a++) {
				neurons[i].w[a] += lr * grad_w[i][a];
			}
		}
		printf("%lf ", neurons[0].w[0]);
		printf("%lf ", neurons[0].w[1]);
		printf("%lf\n", neurons[0].b);
		printf("%lf ", neurons[1].w[0]);
		printf("%lf ", neurons[1].w[1]);
		printf("%lf\n", neurons[1].b);
		printf("%lf ", neurons[2].w[0]);
		printf("%lf ", neurons[2].w[1]);
		printf("%lf\n", neurons[2].b);
		O += 1;
		printf("%d\n", O);
	}
	for (int i = 0; i < 3; i++) {
		SaveW(neurons[i], i);
	}
}