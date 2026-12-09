#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <random>
#include <filesystem>
#include <limits>

class Neuron {
private:
    const int epochs = 10200;
    const int patience = 5;
    int patience_counter;
    float best_mse;
    std::vector<float> weights;
    float bias = 0.0;
    float learning_rate = 0.001;

    float Activation(const float input_) const {
        return input_;
    }
public:
    Neuron(size_t inputs_count) {
        best_mse = std::numeric_limits<float>::max();  
        patience_counter = 0;

        weights.resize(inputs_count);

        for (size_t i = 0; i < weights.size(); i++) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<> distrib(-0.5, 0.5);
            float num = distrib(gen);

            weights[i] += num;
        }
    };

    const float forward(const std::vector<float>& inputs_) const {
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
            weights[i] += learning_rate * 2 * error * inputs_[i];
        }

        bias += learning_rate * 2 * error;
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
                float train_mse = CalculateMSE(data);

                std::cout << "Эпоха " << epoch << ": MSE " << train_mse << "\n";

                if (train_mse < best_mse) {
                    best_mse = train_mse;
                    patience_counter = 0;
                }
                else {
                    patience_counter++;

                    if (patience_counter >= patience) {
                        break;
                    }
                }
            }
        }
    
        std::cout << "\nОбучение завершено!\n";

        SaveMemory(filename);
    }

    float CalculateMSE(const std::vector<std::pair<float, float>>& dataset) const {
        float total_loss = 0.0;

        for (const auto& [x, y] : dataset) {
            std::vector<float> input = {x};
            float actual = forward(input);

            float loss = (y - actual) * (y - actual);
            total_loss += loss;
        }

        return total_loss / dataset.size();
    }
};

const std::string file = "memory.bin";
const float epsilon = 0.001;

int main() {
    Neuron neuro(1);

    std::vector<std::pair<float, float>> training_data = {
        {1.0, 20.0},    
        {2.0, 30.0},    
        {3.0, 40.0},    
        {4.0, 50.0},    
        {5.0, 60.0}
    };

    if (!neuro.LoadMemory(file)) {
        neuro.Train(file, training_data);
    }

    std::vector<std::pair<float, float>> test_data = {
        {6.0, 70.0},   
        {10.0, 110.0},  
        {0.0, 10.0}    
    };

    std::cout << "\nТестирование:\n";

    float test_mse = neuro.CalculateMSE(test_data);
    std::cout << "MSE на тестовых данных: " << test_mse << "\n";

    if (test_mse > epsilon) {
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