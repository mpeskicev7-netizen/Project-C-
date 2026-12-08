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
    const int epochs = 10200;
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

    bool LoadMemory(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);

        if (file.is_open()) {
            size_t size;
            file.read(reinterpret_cast<char*>(&size), sizeof(size));
            weights.resize(size);
            file.read(reinterpret_cast<char*>(weights.data()), size * sizeof(float));
            file.read(reinterpret_cast<char*>(&bias), sizeof(bias));
            
            return true;
        }

        return false;
    }

    void Train(const std::string& filename, std::vector<std::pair<float,float>> data) {
        std::cout << "Начинаю обучение\n";

        for (int epoch = 0; epoch < epochs; epoch++) {
            for (const auto& [x, y] : data) {
                std::vector<float> input = {x};
                train(input, y);
            }

            if (epoch % 10 == 0) {
                std::vector<float> test_input = {3.0};
                float prediction = forward(test_input);
                std::cout << "Эпоха " << epoch << ": предсказание для x=3 -> " 
                        << prediction << " (ожидалось 7.0)\n";
            }
        }
    
        std::cout << "\nОбучение завершено!\n";

        SaveMemory(filename);
    }
};

const std::string file = "memory.bin";
const float epsilon = 0.001;

int main() {
    Neuron neuro(1);

    std::vector<std::pair<float, float>> training_data = {
        {1.0, 5.0},    
        {2.0, 8.0},    
        {3.0, 11.0},    
        {4.0, 14.0},    
        {5.0, 17.0}
    };

    if (!neuro.LoadMemory(file)) {
        neuro.Train(file, training_data);
    }

    std::vector<std::pair<float, float>> test_data = {
        {6.0, 20.0},   
        {10.0, 32.0},  
        {0.0, 2.0}    
    };
    
    float total_error = 0.0;
    int count = 0;

    std::cout << "\nТестирование:\n";
    for (const auto& [x, expected] : test_data) {
        std::vector<float> input = {x};
        float prediction = neuro.forward(input);
        float error = std::abs(expected - prediction);
        count++;
        total_error += error;
    }

    float average_error = total_error / count;

    std::cout << "Средняя ошибка: " << average_error << "\n";
    if (average_error > epsilon) {
        neuro.Train(file, training_data);
    }

    for (const auto& [actual, expect] : test_data) {
        std::vector<float> input = {actual};
        float prediction = neuro.forward(input);
        float error = std::abs(expect - prediction);
        std::cout << "x = " << actual << " -> предсказание: " << prediction << ", ожидалось: " << expect << " Ошибка составила: " << error << "\n";
    }
    
    return 0;
    
}