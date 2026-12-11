#pragma once

#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>

class Normalize {
private:
    float x_mean = 0.0;
    float x_std = 0.0;
    float y_mean = 0.0;
    float y_std = 0.0;
public:
    void Fit(const std::vector<std::pair<float, float>>& train_data);
    std::vector<std::pair<float, float>> Transform(const std::vector<std::pair<float, float>>& data);
    float InverseTransform(float y_norm) const;
    float TransformX(float x_trans) const; 
    void SaveNorm(const std::string& filename);
    bool LoadNorm(const std::string& filename);
};