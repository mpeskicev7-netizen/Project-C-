#pragma once

#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <random>
#include <filesystem>
#include <limits>
#include "normalize.hpp"

class Neuron {
private:
    const int epochs = 10200;
    const int patience = 10;
    int patience_counter;
    float best_mse;
    std::vector<float> weights;
    float bias = 0.0;
    float learning_rate = 0.001;

    float Activation(const float input_) const;
public:
    Neuron(size_t inputs_count);
    const float forward(const std::vector<float>& inputs_) const;
    void train(const std::vector<float>& inputs_, float expected);
    void SaveMemory(const std::string& filename);
    bool LoadMemory(const std::string& filename);
    std::vector<std::pair<float, float>> LoadDataSet(const std::string& filename);
    void Train(const std::string& filename, const std::vector<std::pair<float, float>>& data, const std::vector<std::pair<float, float>>& val_data);
    float Validate(const std::vector<std::pair<float, float>>& dataset) const;
    void Test(const std::vector<std::pair<float, float>>& data, const Normalize& normalizer) const;
};