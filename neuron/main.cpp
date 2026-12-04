#include <iostream>
#include <cmath>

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
};

const float epsilon = 0.001;

int main() {
    Neuron neuro;

    float km = 100.0;
    float ml = 62.137;
    int i = 0;

    while (std::abs(neuro.Result(km) - ml) > epsilon) {
        i++;
        std::cout << "Идет обучение, попытка: " << i << std::endl;
        neuro.corrResult(km, ml);
    }
    
    std::cout << "Обучение завершено, результат: " << neuro.Result(km) << std::endl;
}