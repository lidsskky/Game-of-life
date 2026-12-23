#pragma once
#include <random>

class Wheel {
private:
    std::mt19937 random_generator;
public:
    Wheel() : random_generator(std::random_device{}()) {}

    int spin(int maximum = 5){
        std::uniform_int_distribution<int> number(1, maximum);
        return number(random_generator);
    }
};