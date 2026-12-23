#pragma once
#include <vector>
#include "Cell.hpp"
#include "ERROR.hpp"

class Board {
private:
    int cells_amount = 30;
    std::vector<Cell> road;

public:
    Board() {
        std::string type;
        for (int i = 0; i < cells_amount; i++) {
            if (i == 0) type = "start";
            else if (is_finish(i)) type = "end";
            else if (i == 1 || i == 5 || i == 9 || i == 13 || i == 15 || i == 17 || i == 21 || i == 25 || i == 26) type = "fork";
            else if (i == 2 || i == 7 || i == 14 || i == 19 || i == 23 || i == 27) type = "action";
            else if (i == 3 || i == 11 || i == 16 || i == 22 || i == 24 || i == 28) type = "loss";
            else type = "bonus";

            road.push_back(Cell(type, i));
        }
    }

    int finish() const { return cells_amount - 1; }
    bool is_finish(int i) const { return i == finish(); }

    const Cell& get_cell(int i) const {
        if (i < 0 || i >= cells_amount) throw IndexOutOfRange();
        return road[i];
    }
};
