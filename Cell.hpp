#pragma once
#include <string>

class Cell{
    private:
        std::string type;
        int position;
    public:
        Cell(const std::string& ttype, int pos);

        std::string get_type() const;
        int get_position() const;
};
