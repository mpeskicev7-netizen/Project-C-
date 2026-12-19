#include "neuron.hpp"

Neuron::Neuron(size_t inputs_count) {
    best_bse = std::numeric_limits<float>::max();  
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

void Neuron::train(const std::vector<float>& inputs_, float expected, float learning_rate) {
    float actual = forward(inputs_);
    float error = expected - actual;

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

std::vector<DataPoint> Neuron::LoadDataSet(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    std::vector<DataPoint> data;

    while (std::getline(file, line)) {
        size_t start = line.find("{");
        size_t end = line.find("}");

        if (start == std::string::npos || end == std::string::npos) {
            continue;
        }

        std::string content = line.substr(start + 1, end - start - 1);

        std::stringstream ss(content);

        float x1, x2, y;
        char comma;

        if (!(ss >> x1 >> comma >> x2 >> comma >> y)) {
            continue;  
        }

        DataPoint point;
        point.inputs = {x1, x2};
        point.target = y;

        data.push_back(point);
    }

    return data;
}

void Neuron::Train(const std::string& filename, const std::vector<DataPoint>& data, const std::vector<DataPoint>& val_data) {
    std::cout << "Начинаю обучение\n";

    for (int epoch = 0; epoch < epochs; epoch++) {
        float current_lr = GetLearningRate(epoch);

        if (epoch % 1000 == 0) {
            std::cout << "Эпоха " << epoch << ", LR: " << current_lr << "\n";
        }

        for (const DataPoint& point : data) {
            train(point.inputs, point.target, current_lr);
        }

        if (epoch % 10 == 0) {
            float bse = Validate(val_data);

            if (bse < best_bse) {
                best_bse = bse;
                patience_counter = 0;
            }
            else {
                patience_counter++;

                if (patience_counter >= patience) {
                    std::cout << "Early stopping на эпохе " << epoch << "\n";
                    break;
                }
            }
        }
    }

    std::cout << "\nОбучение завершено!\n";

    SaveMemory(filename);

}

float Neuron::Validate(const std::vector<DataPoint>& dataset) const {
    float total_loss = 0.0;

    for (const DataPoint& point : dataset) {
        float actual = forward(point.inputs);
        actual = std::max(1e-7f, std::min(actual, 1.0f - 1e-7f));
        float loss = -(point.target * log(actual) + (1 - point.target) * log(1 - actual));
        total_loss += loss;
    }

    return total_loss / dataset.size();
}

void Neuron::Test(const std::vector<DataPoint>& data, const Normalize& normalizer) const {
    float total_loss = 0.0;
    int correct_prediction = 0;

    for (const DataPoint& point : data) {
        std::vector<float> inputs_norm;

        for (size_t i = 0; i < point.inputs.size(); i++) {
            inputs_norm.push_back(normalizer.TransformX(point.inputs[i], i));
        }

        float prediction = forward(inputs_norm);
        prediction = std::max(1e-7f, std::min(prediction, 1.0f - 1e-7f));

        int predicted_class = (prediction >= 0.5f) ? 1 : 0;
        int actual_class = static_cast<int>(point.target);

        float loss = -(point.target * log(prediction) + (1 - point.target) * log(1 - prediction));
        total_loss += loss;

        if (predicted_class == actual_class) {
            correct_prediction++;
        }

        std::cout << "x1=" << point.inputs[0] << ", x2=" << point.inputs[1]
                  << " -> вероятность: " << prediction
                  << ", класс: " << predicted_class
                  << ", ожидалось: " << actual_class
                  << (predicted_class == actual_class ? "YES" : " NO") << "\n";
    }

    float avg_bse = total_loss / data.size();
    float accuracy = (float)correct_prediction / data.size() * 100.0;

    std::cout << "\nAverage BCE: " << avg_bse << "\n";
    std::cout << "Accuracy: " << accuracy << "% (" 
              << correct_prediction << "/" << data.size() << ")\n";
}

float Neuron::GetLearningRate(int epoch) const {
    float progress = static_cast<float>(epoch) / epochs;  
    float cosine = std::cos(M_PI * progress);  
    return min_learning_rate + 0.5f * (base_learning_rate - min_learning_rate) * (1.0f + cosine);
}