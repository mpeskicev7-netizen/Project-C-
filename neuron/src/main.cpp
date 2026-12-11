#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <random>
#include <filesystem>
#include <limits>
#include "neuron.hpp"

const std::string data_dir = "../data/";
const std::string model_dir = "../models/";
const std::string train_file = data_dir + "train.txt";
const std::string val_file = data_dir + "val.txt";
const std::string test_file = data_dir + "test.txt";
const std::string model_file = model_dir + "memory.bin";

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