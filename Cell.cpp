#include "Cell.hpp"

Cell::Cell(const std::string& ttype, int pos){
    type = ttype;
    position = pos;
}

std::string Cell::get_type() const { return type; }
int Cell::get_position() const { return position; }