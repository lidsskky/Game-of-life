#pragma once
#include <string>

inline std::string rub(int amount) {
    std::string s = std::to_string(amount);
    int start = 0;
    if (amount < 0) start = 1;

    for (int i = int(s.size()) - 3; i > start; i-=3){
        s.insert(i, " ");
    }
    return s;
}
