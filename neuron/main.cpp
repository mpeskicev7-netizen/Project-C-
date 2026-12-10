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
    float learning_rate = 0.0001;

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

    std::vector<std::pair<float, float>> LoadDataSet(const std::string& filename) {
        std::ifstream file(filename);
        std::string line;
        std::vector<std::pair<float, float>> data;

        while (std::getline(file, line)) {
            size_t start = line.find("{");
            size_t end = line.find("}");
            if (start == std::string::npos || end == std::string::npos) {
                continue;
            }

            std::string content = line.substr(start + 1, end - start - 1);

            size_t comma = content.find(",");
            if (comma == std::string::npos) {
                continue;
            }

            std::string first_data = content.substr(0, comma);
            std::string second_data = content.substr(comma + 1);

            float input_ = std::stof(first_data);
            float expected = std::stof(second_data);

            data.push_back({input_, expected});
        }

        return data;
    }

    void Train(const std::string& filename, const std::vector<std::pair<float, float>>& data, const std::vector<std::pair<float, float>>& val_data) {
        std::cout << "Начинаю обучение\n";

        for (int epoch = 0; epoch < epochs; epoch++) {
            for (const auto& [x, y] : data) {
                train({x}, y);
            }

            if (epoch % 10 == 0) {

                float mse = Validate(val_data);

                if (mse < best_mse) {
                    best_mse = mse;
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

    float Validate(const std::vector<std::pair<float, float>>& dataset) const {
        float total_loss = 0.0;

        for (const auto& [x, y] : dataset) {
            std::vector<float> input = {x};
            float actual = forward(input);

            float loss = (y - actual) * (y - actual);
            total_loss += loss;
        }

        return total_loss / dataset.size();
    }

    void Test(const std::vector<std::pair<float, float>>& data) const {
        float test_mse = Validate(data);
        std::cout << "MSE на тестовых данных: " << test_mse << "\n\n";

        for (const auto& [actual, expect] : data) {
            std::vector<float> input = {actual};
            float prediction = forward(input);
            float error = std::abs(expect - prediction);
            std::cout << "x = " << actual << " -> предсказание: " << prediction << ", ожидалось: " << expect << ", ошибка: " << error << "\n";
        }
    }
};

const std::string data_dir = "../data/";
const std::string model_dir = "../models/";
const std::string train_file = data_dir + "train.txt";
const std::string val_file = data_dir + "val.txt";
const std::string test_file = data_dir + "test.txt";
const std::string model_file = model_dir + "memory.bin";
const float epsilon = 0.001;

int main() {
    Neuron neuro(1);

    std::vector<std::pair<float, float>> train_data = neuro.LoadDataSet(train_file);
    std::vector<std::pair<float, float>> val_data = neuro.LoadDataSet(val_file);
    std::vector<std::pair<float, float>> test_data = neuro.LoadDataSet(test_file);

    if (!neuro.LoadMemory(model_file)) {
        neuro.Train(model_file, train_data, val_data);
    }

    std::cout << "\nТестирование:\n";

    neuro.Test(test_data);
    
    return 0;
}