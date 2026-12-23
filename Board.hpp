#pragma once
#include <vector>
#include "Cell.hpp"
#include "ERROR.hpp"

class Board {
private:
    int cells_amount = 30;
    std::vector<Cell> road;

public:
    Board();

    int finish() const;
    bool is_finish(int i) const;

    const Cell& get_cell(int i) const;
};
