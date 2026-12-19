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

	std::string filepath = "../weight/Neuron(" + std::to_string(number) + ").txt";
	FILE* file = fopen(filepath.c_str(), "w");
}

std::vector<Neuron> LoadNeurons()
{
	std::vector<Neuron> neurons;
	neurons.reserve(4);

	for (int i = 0; i < 4;i++) {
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

	std::vector<Neuron> neurons = LoadNeurons();
	while (true) {
		std::cout << "enter inputs\n";
		int input1, input2;
		std::cin >> input1 >> input2;

		std::vector<double> inputs{ static_cast<double>(input1), static_cast<double>(input2) };
		std::vector<double> hidden{ WorkNeuron(neurons[0], inputs), WorkNeuron(neurons[1], inputs) };


		if (WorkNeuron(neurons[2], hidden) > WorkNeuron(neurons[3], hidden)) {
			printf("1\n");
		}
		else
		{
			printf("0\n");
		}
	}
}