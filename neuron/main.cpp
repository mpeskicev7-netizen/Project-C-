#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <random>
#include <filesystem>

class Neuron {
private:
    std::vector<float> weights;
    float bias = 0.0;
    float learning_rate = 0.001;

    float Activation(const float input_) {
        return input_;
    }
public:
    Neuron(size_t inputs_count) {
        weights.resize(inputs_count);

        for (size_t i = 0; i < weights.size(); i++) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<> distrib(-0.5, 0.5);
            float num = distrib(gen);

            weights[i] += num;
        }
    };

    const float forward(const std::vector<float>& inputs_) {
        if (inputs_.size() == weights.size()) {
            float z = 0.0;
            for (size_t i = 0; i < inputs_.size(); i++) {
                z += inputs_[i] * weights[i];
            }
            z += bias;

            return Activation(z);
        }
        else {
            throw std::runtime_error("На вход пришло больше чем весов");
        }
    }

    void train(const std::vector<float>& inputs_, float expected) {
        float actual = forward(inputs_);
        float error = expected - actual;

        for (size_t i = 0; i < inputs_.size(); i++) {
            weights[i] += learning_rate * error * inputs_[i];
        }

        bias += learning_rate * error;
    }

    void SaveMemory(const std::string& filename) {
        std::ofstream file(filename, std::ios::binary);

        if (file.is_open()) {
            size_t size = weights.size();
            file.write(reinterpret_cast<const char*>(&size), sizeof(size));
            file.write(reinterpret_cast<const char*>(weights.data()), size * sizeof(float));
            file.write(reinterpret_cast<const char*>(&bias), sizeof(bias));
        }
    }

    void LoadMemory(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);

        if (file.is_open()) {
            size_t size;
            file.read(reinterpret_cast<char*>(&size), sizeof(size));
            weights.resize(size);
            file.read(reinterpret_cast<char*>(weights.data()), size * sizeof(float));
            file.read(reinterpret_cast<char*>(&bias), sizeof(bias));
        }
    }
};

const std::string file = "memory.bin";

int main() {
    Neuron neuro(1);

    neuro.LoadMemory(file);

    std::vector<std::pair<float, float>> training_data = {
        {1.0, 3.0},    
        {2.0, 5.0},    
        {3.0, 7.0},    
        {4.0, 9.0},    
        {5.0, 11.0}
    };

    const int epochs = 10200;

    if (!std::filesystem::exists(file)) {
        std::cout << "Начинаю обучение\n";

        for (int epoch = 0; epoch < epochs; epoch++) {
            for (const auto& [x, y] : training_data) {
                std::vector<float> input = {x};
                neuro.train(input, y);
            }

            if (epoch % 10 == 0) {
                std::vector<float> test_input = {3.0};
                float prediction = neuro.forward(test_input);
                std::cout << "Эпоха " << epoch << ": предсказание для x=3 -> " 
                        << prediction << " (ожидалось 7.0)\n";
            }
        }
    
        std::cout << "\nОбучение завершено!\n";

        neuro.SaveMemory(file);
    }

    std::vector<std::pair<float, float>> test_data = {
        {5.0, 11.0},   
        {12.0, 25.0},  
        {2.5, 6.0}    
    };
    
    std::cout << "\nТестирование:\n";
    for (const auto& [x, expected] : test_data) {
        std::vector<float> input = {x};
        float prediction = neuro.forward(input);
        std::cout << "x = " << x << " -> предсказание: " << prediction 
                  << ", ожидалось: " << expected << "\n";
    }
    
    return 0;
    
}