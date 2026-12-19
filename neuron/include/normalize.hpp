#pragma once

#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <string>
#include "datapoint.hpp"

class Normalize {
private:
    std::vector<float> x_means;
    std::vector<float> x_stds;
public:
    void Fit(const std::vector<DataPoint>& train_data);
    std::vector<DataPoint> Transform(const std::vector<DataPoint>& data);
    float TransformX(float x_trans, size_t index) const; 
    void SaveNorm(const std::string& filename);
    bool LoadNorm(const std::string& filename);
};