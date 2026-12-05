#include <iostream>
#include <cmath>
#include <string>
#include <fstream>

class Neuron {
private:
    float weight = 0.5;
    float correction = 0.00001;

public:
    float Result(float input_) {
        return input_ * weight;
    }

    void corrResult(float input_, float expResult) {
        if (Result(input_) != expResult && Result(input_) < expResult) {
            weight += correction;
        }
        else {
            weight -= correction;
        }
    }

    void checkMemory(const std::string& filename) {
        std::ifstream file(filename);

        if (file.is_open()) {
            file >> weight;
            file.close();
        }
    }

    void updateMemory(const std::string& filename) {
        std::ofstream file(filename);

        if (file.is_open()) {
            file << weight;
            file.close();
        }
    }
};

const float epsilon = 0.001;

int main() {
    Neuron neuro;

    float km = 100.0;
    float ml = 62.137;
    int i = 0;

    const std::string filename = "memory.txt";

    neuro.checkMemory(filename);

    while (std::abs(neuro.Result(km) - ml) > epsilon) {
        i++;
        std::cout << "Идет обучение, попытка: " << i << std::endl;
        neuro.corrResult(km, ml);
    }

    neuro.updateMemory(filename);
    
    std::cout << "Обучение завершено, результат: " << neuro.Result(km) << std::endl;
}