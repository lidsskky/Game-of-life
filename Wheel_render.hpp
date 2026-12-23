#pragma once
#include "Window.hpp"

class Wheel_render {
public:
    void draw(Window& w, int maximum, int active) {
        w.circle(952, 182, 105, w.accent);

        int x[] = { 952, 993, 1018, 1018, 993, 952, 911, 886, 886, 911 };
        int y[] = { 112, 126, 161, 203, 238, 252, 238, 203, 161, 126 };

        for (int i = 0; i < maximum; i++) {
            int point = i;
            if (maximum == 5) point = i * 2;

            int number = i + 1;
            sf::Color fill = w.paper;
            if (number == active) fill = w.rose;

            w.circle(x[point], y[point], 21, fill);
            w.text(std::to_string(number), x[point], y[point], 17, w.ink);
        }
    }
};
