#pragma once
#include <string>

class House{
    public:
        std::string name;
        int price;
        int points;

        House(const std::string& t_name, int t_price, int t_points);

        int sale_price() const;
};
