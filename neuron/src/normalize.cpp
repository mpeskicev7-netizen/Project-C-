#include "normalize.hpp"

void Normalize::Fit(const std::vector<std::pair<float, float>>& train_data) {
    float sum_x = 0.0;
    float sum_y = 0.0;
    float sum_diff_x = 0.0;
    float sum_diff_y = 0.0;

    for (const auto& [x, y] : train_data) {
        sum_x += x;
        sum_y += y;
    }

    x_mean = sum_x / train_data.size();
    y_mean = sum_y / train_data.size();

    for (const auto& [x, y] : train_data) {
        sum_diff_x += (x - x_mean) * (x - x_mean);
        sum_diff_y += (y - y_mean) * (y - y_mean);
    }

    x_std = std::sqrt(sum_diff_x / train_data.size());
    y_std = std::sqrt(sum_diff_y / train_data.size());
}

std::vector<std::pair<float, float>> Normalize::Transform(const std::vector<std::pair<float, float>>& data) {
    std::vector<std::pair<float, float>> norm_data;
    float x_norm = 0.0;
    float y_norm = 0.0;

    for (const auto& [x, y] : data) {
        x_norm = (x - x_mean) / x_std;
        y_norm = (y - y_mean) / y_std;

        norm_data.push_back({x_norm, y_norm});
    }

    return norm_data;
}

float Normalize::InverseTransform(float y_norm) const {
    float y = y_norm * y_std + y_mean;

    return y;
}

float Normalize::TransformX(float x_trans) const {
    float x_norm = (x_trans - x_mean) / x_std;

    return x_norm;
}

void Normalize::SaveNorm(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&x_mean), sizeof(x_mean));
        file.write(reinterpret_cast<const char*>(&y_mean), sizeof(y_mean));
        file.write(reinterpret_cast<const char*>(&x_std), sizeof(x_std));
        file.write(reinterpret_cast<const char*>(&y_std), sizeof(y_std));
    }
}

bool Normalize::LoadNorm(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(&x_mean), sizeof(x_mean));
        file.read(reinterpret_cast<char*>(&y_mean), sizeof(y_mean));
        file.read(reinterpret_cast<char*>(&x_std), sizeof(x_std));
        file.read(reinterpret_cast<char*>(&y_std), sizeof(y_std));

        return true;
    }

    return false;
}