#include "normalize.hpp"

void Normalize::Fit(const std::vector<DataPoint>& train_data) {
    size_t num_inputs = train_data[0].inputs.size();

    x_means.resize(num_inputs);
    x_stds.resize(num_inputs);

    for (int i = 0; i < num_inputs; i++) {
        float sum = 0.0;
        float sum_diff = 0.0;

        for (const DataPoint& point : train_data) {
            sum += point.inputs[i];
        }

        x_means[i] = sum / train_data.size();

        for (const DataPoint& point : train_data) {
            sum_diff += (point.inputs[i] - x_means[i]) * (point.inputs[i] - x_means[i]);
        }

        x_stds[i] = sqrt(sum_diff / train_data.size());
    }
}

std::vector<DataPoint> Normalize::Transform(const std::vector<DataPoint>& data) {
    std::vector<DataPoint> normalized_data;

    for (const DataPoint& point : data) {
        DataPoint point_norm = point;

        for (size_t i = 0; i < point.inputs.size(); i++) {
            point_norm.inputs[i] = TransformX(point.inputs[i], i);
        }

        normalized_data.push_back(point_norm);
    }

    return normalized_data;
}

float Normalize::TransformX(float x_trans, size_t index) const {
    return (x_trans - x_means[index]) / x_stds[index];
}

void Normalize::SaveNorm(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    if (file.is_open()) {
        size_t size_m = x_means.size();
        size_t size_s = x_stds.size();

       file.write(reinterpret_cast<const char*>(&size_m), sizeof(size_m));
       file.write(reinterpret_cast<const char*>(x_means.data()), size_m * sizeof(float));
       file.write(reinterpret_cast<const char*>(&size_s), sizeof(size_s));
       file.write(reinterpret_cast<const char*>(x_stds.data()), size_s * sizeof(float));
    }
}

bool Normalize::LoadNorm(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (file.is_open()) {
        size_t size_m;
        size_t size_s;

        file.read(reinterpret_cast<char*>(&size_m), sizeof(size_m));
        x_means.resize(size_m);
        file.read(reinterpret_cast<char*>(x_means.data()), size_m * sizeof(float));
        file.read(reinterpret_cast<char*>(&size_s), sizeof(size_s));
        x_stds.resize(size_s);
        file.read(reinterpret_cast<char*>(x_stds.data()), size_s * sizeof(float));

        return true;
    }

    return false;
}