#pragma once
#include "Wheel_render.hpp"
#include "End_render.hpp"

class Render {
private:
    Window& w;
    Game& game;
    Wheel_render wheel;
    End_render end;
    sf::Clock timer;

    void board();

    void draw_cell(const Cell& cell, int x, int y);

    void draw_token(int i, int x, int y, bool dark);

    void panel();

    void draw_rules();

    void draw_player();

    sf::IntRect button(int i);

    void click(int x, int y);

    void draw_buttons();

    void update();

public:
    Render(Window& t_window, Game& t_game);

    void draw();

    void run();
};
