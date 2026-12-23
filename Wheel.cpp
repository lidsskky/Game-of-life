#include "Wheel.hpp"

Wheel::Wheel() : random_generator(std::random_device{}()) {}

int Wheel::spin(int maximum) {
    std::uniform_int_distribution<int> number(1, maximum);
    return number(random_generator);
}