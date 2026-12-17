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
    return 1.0 / (1.0 + exp(-input_));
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
    float error = actual - expected;

    for (size_t i = 0; i < inputs_.size(); i++) {
        weights[i] += learning_rate * error * inputs_[i];
    }

    bias += learning_rate * error;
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

std::vector<DataPoint> Neuron::LoadDataSet(const std::string& filename) {}

void Neuron::Train(const std::string& filename, const std::vector<DataPoint>& data, const std::vector<DataPoint>& val_data) {}

float Neuron::Validate(const std::vector<DataPoint>& dataset) const {}

void Neuron::Test(const std::vector<DataPoint>& data, const Normalize& normalizer) const {}