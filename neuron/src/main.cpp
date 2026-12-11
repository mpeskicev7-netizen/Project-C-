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
#include "normalize.hpp"

const std::string data_dir = "../data/";
const std::string model_dir = "../models/";
const std::string train_file = data_dir + "train.txt";
const std::string val_file = data_dir + "val.txt";
const std::string test_file = data_dir + "test.txt";
const std::string model_file = model_dir + "memory.bin";
const std::string normalize_file = model_dir + "normalize.bin";

int main() {
    Neuron neuro(1);
    Normalize normalizer;

    std::vector<std::pair<float, float>> train_data = neuro.LoadDataSet(train_file);
    std::vector<std::pair<float, float>> val_data = neuro.LoadDataSet(val_file);
    std::vector<std::pair<float, float>> test_data = neuro.LoadDataSet(test_file);

    bool model_exists = std::filesystem::exists(model_file);
    bool normalize_exists = std::filesystem::exists(normalize_file);

    if (model_exists && normalize_exists) {
        std::cout << "Загрузка модели...\n";
        normalizer.LoadNorm(normalize_file);
        neuro.LoadMemory(model_file);
    } else {
        std::cout << "Модель не найдена. Начинаю обучение с нуля...\n\n";
        
        normalizer.Fit(train_data);
        
        std::vector<std::pair<float, float>> train_norm = normalizer.Transform(train_data);
        std::vector<std::pair<float, float>> val_norm = normalizer.Transform(val_data);

        neuro.Train(model_file, train_norm, val_norm);

        normalizer.SaveNorm(normalize_file);
        std::cout << "Модель и нормализация сохранены.\n";
    }

    std::cout << "\nТестирование:\n";
    neuro.Test(test_data, normalizer);
    
    return 0;
}