#pragma once
#include <random>

class Wheel {
private:
    std::mt19937 random_generator;
public:
    Wheel();

    int spin(int maximum = 5);
};
