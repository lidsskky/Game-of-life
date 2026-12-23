#pragma once
#include "Window.hpp"
#include "Game.hpp"

class End_render {
public:
    void draw(Window& w, const Game& game) {
        w.text("Все достигли пенсии!", 580, 65, 36, w.paper);

        std::string names[] = { "Место", "Игрок", "Деньги", "Долги",
                               "Богатство", "Семья", "Счастье", "Итог" };
        int x[] = { 82, 200, 350, 505, 643, 759, 872, 1030 };
        for (int i = 0; i < 8; i++) {
            w.text(names[i], x[i], 145, 16, w.paper);
        }

        int rank = 1;
        for (int i = 0; i < game.get_size(); i++) {
            const Player& p = game.get_player(i);
            if (i > 0 && p.final_score() != game.get_player(i - 1).final_score()) {
                rank = i + 1;
            }

            int y = 207 + i * 90;
            sf::Color fill = w.paper;
            if (rank == 1) fill = w.rose;
            w.box(30, y - 37, 1100, 74, fill);

            std::string values[] = {
                std::to_string(rank), p.name, rub(p.get_money()), rub(p.get_debt_total()),
                std::to_string(p.wealth_points), std::to_string(p.family_points),
                std::to_string(p.happiness_points), rub(p.final_score())
            };
            for (int j = 0; j < 8; j++) {
                w.text(values[j], x[j], y, 19, w.ink, 146);
            }
        }
    }
};
