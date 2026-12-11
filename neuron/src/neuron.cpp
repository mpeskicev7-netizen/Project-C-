#include "neuron.hpp"

Neuron::Neuron(size_t inputs_count) {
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
}

float Neuron::Activation(const float input_) const {
    return input_;
}

const float Neuron::forward(const std::vector<float>& inputs_) const {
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

void Neuron::train(const std::vector<float>& inputs_, float expected) {
    float actual = forward(inputs_);
    float error = expected - actual;

    for (size_t i = 0; i < inputs_.size(); i++) {
        weights[i] += learning_rate * 2 * error * inputs_[i];
    }

    bias += learning_rate * 2 * error;
}

void Neuron::SaveMemory(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    if (file.is_open()) {
        size_t size = weights.size();
        file.write(reinterpret_cast<const char*>(&size), sizeof(size));
        file.write(reinterpret_cast<const char*>(weights.data()), size * sizeof(float));
        file.write(reinterpret_cast<const char*>(&bias), sizeof(bias));
    }
}

bool Neuron::LoadMemory(const std::string& filename) {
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

std::vector<std::pair<float, float>> Neuron::LoadDataSet(const std::string& filename) {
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

void Neuron::Train(const std::string& filename, const std::vector<std::pair<float, float>>& data, const std::vector<std::pair<float, float>>& val_data) {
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

float Neuron::Validate(const std::vector<std::pair<float, float>>& dataset) const {
    float total_loss = 0.0;

    for (const auto& [x, y] : dataset) {
        std::vector<float> input = {x};
        float actual = forward(input);

        float loss = (y - actual) * (y - actual);
        total_loss += loss;
    }

    return total_loss / dataset.size();
}

void Neuron::Test(const std::vector<std::pair<float, float>>& data, const Normalize& normalizer) const {
    float total_loss = 0.0;

    for (const auto& [actual, expect] : data) {
        float x_norm = normalizer.TransformX(actual);
        float prediction_norm = forward({x_norm});
        float prediction = normalizer.InverseTransform(prediction_norm);
        float error = std::abs(expect - prediction);
        float loss = (expect - prediction) * (expect - prediction);
        total_loss += loss;
        std::cout << "x = " << actual << " -> предсказание: " << prediction << ", ожидалось: " << expect << ", ошибка: " << error << "\n";
    }

    float mse = total_loss / data.size();

    std::cout << "MSE на тестах составило: " << mse << "\n";
}