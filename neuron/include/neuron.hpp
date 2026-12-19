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
#include "datapoint.hpp"

class Normalize;

class Neuron {
private:
    const int epochs = 10200;
    const int patience = 10;
    int patience_counter;
    float best_bse;
    std::vector<float> weights;
    float bias = 0.0;
    float base_learning_rate = 0.01;
    float min_learning_rate = 0.0001;

    float Activation(const float input_) const;
public:
    Neuron(size_t inputs_count);
    const float forward(const std::vector<float>& inputs_) const;
    void train(const std::vector<float>& inputs_, float expected, float learning_rate);
    void SaveMemory(const std::string& filename);
    bool LoadMemory(const std::string& filename);
    std::vector<DataPoint> LoadDataSet(const std::string& filename);
    void Train(const std::string& filename, const std::vector<DataPoint>& data, const std::vector<DataPoint>& val_data);
    float Validate(const std::vector<DataPoint>& dataset) const;
    void Test(const std::vector<DataPoint>& data, const Normalize& normalizer) const;
    float GetLearningRate(int epoch) const;
};