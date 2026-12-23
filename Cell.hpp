#pragma once
#include <string>

class Cell{
    private:
        std::string type;
        int position;
    public:
        Cell(const std::string &ttype, int pos){
            type = ttype;
            position = pos;
        }

        std::string get_type() const {return type;}
        int get_position() const {return position;}
};