#include "House.hpp"

House::House(const std::string& t_name, int t_price, int t_points) {
    name = t_name;
    price = t_price;
    points = t_points;
}

int House::sale_price() const { return price * 7 / 10; }