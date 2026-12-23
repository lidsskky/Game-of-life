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

    void board() {
        const Board& road = game.get_board();
        for (int i = 0; i <= road.finish(); i++) {
            int row = i / 6;
            int col = i % 6;
            if (row % 2 == 1) col = 5 - col;
            draw_cell(road.get_cell(i), 32 + col * 120, 22 + row * 105);
        }
    }

    void draw_cell(const Cell& cell, int x, int y) {
        int pos = cell.get_position();
        const Json& style = w.data.at("cells").at(cell.get_type());
        if (game.get_size() > 0 && game.player().pos == pos) {
            w.box(x - 4, y - 4, 112, 95, w.rose);
        }
        w.box(x, y, 104, 87, color(style.at("color")));

        bool dark = pos == 0 || game.get_board().is_finish(pos);
        sf::Color label = w.ink;
        if (dark) label = w.paper;
        w.text(std::to_string(pos), x + 52, y + 24, 17, label);

        bool occupied = false;
        for (int i = 0; i < game.get_size(); i++) {
            if (game.get_player(i).pos == pos) {
                draw_token(i, x + 16 + 24 * i, y + 59, dark);
                occupied = true;
            }
        }
        if (!occupied) w.text(style.at("name"), x + 52, y + 59, 16, label, 98);
    }

    void draw_token(int i, int x, int y, bool dark) {
        sf::Color fill = w.players[i];
        sf::Color digit = w.paper;
        if (dark) {
            fill += sf::Color(90, 90, 90);
            digit = w.ink;
        }
        w.circle(x, y, 11, fill);
        w.text(std::to_string(i + 1), x, y, 13, digit);
    }

    void panel() {
        w.box(768, 22, 368, 507, w.paper);
        int active = game.number;
        if (game.state == Game::Spin) {
            int ticks = timer.getElapsedTime().asMilliseconds() / 70;
            active = 1 + ticks % game.maximum;
        }
        wheel.draw(w, game.maximum, active);
        if (game.state == Game::Menu) draw_rules();
        else draw_player();
    }

    void draw_rules() {
        w.text("КОЛЕСО", 952, 48, 20, w.ink);
        w.text("Правила игры:", 952, 336, 23, w.ink);
        w.text("Копи деньги и набирай очки", 952, 386, 17, w.ink);
        w.text("богатства, семьи и счастья.", 952, 413, 17, w.ink);
        w.text("В конце будут подведены  итоги", 952, 458, 17, w.accent);
        w.text("и выбран победитель!", 952, 486, 17, w.ink);
    }

    void draw_player() {
        const Player& p = game.player();
        w.text(p.name, 952, 48, 21, w.players[game.curr]);
        w.text(p.job + "    Зарплата " + rub(p.salary), 952, 316, 17, w.ink, 344);
        w.text("Деньги", 842, 355, 17, w.ink);
        w.text(rub(p.get_money()), 1027, 355, 20, w.accent);
        w.text("Долги", 842, 389, 17, w.ink);
        w.text(rub(p.get_debt_total()), 1027, 389, 18, w.ink);
        std::string labels[] = { "Богатство","Семья","Счастье" };
        int values[] = { p.wealth_points,p.family_points,p.happiness_points };
        for (int i = 0; i < 3; i++) {
            w.text(std::to_string(values[i]), 834 + i * 118, 433, 24, w.ink);
            w.text(labels[i], 834 + i * 118, 462, 14, w.ink);
        }
        w.text("Жильё " + std::to_string(p.houses.size()) + "     Дети " +
            std::to_string(p.kids) + "     Дипломы " +
            std::to_string(p.number_of_educations), 952, 500, 15, w.accent);
    }

    sf::IntRect button(int i) {
        int count = int(game.options.size());
        if (count == 1) return sf::IntRect(360, 612, 440, 62);
        int width = 552;
        if (count == 3) width = 364;
        int x = 22 + i * (width + 12);
        return sf::IntRect(x, 612, width, 62);
    }

    void click(int x, int y) {
        for (int i = 0; i < int(game.options.size()); i++) {
            if (button(i).contains(x, y)) {
                game.click(i);
                timer.restart();
                return;
            }
        }
    }

    void draw_buttons() {
        sf::Vector2i pixel = sf::Mouse::getPosition(w.window);
        sf::Vector2f mouse = w.window.mapPixelToCoords(pixel);
        for (int i = 0; i < int(game.options.size()); i++) {
            sf::IntRect b = button(i);
            sf::Color fill = w.accent;
            sf::Color label = w.paper;
            if (b.contains(int(mouse.x), int(mouse.y))) {
                fill = w.rose;
                label = w.ink;
            }
            w.box(b.left, b.top, b.width, b.height, fill);
            int x = b.left + b.width / 2;
            int y = b.top + b.height / 2;
            w.text(game.options[i], x, y, 18, label, b.width - 20);
        }
    }

    void update() {
        int ms = timer.getElapsedTime().asMilliseconds();
        int delay;
        if (game.state == Game::Spin) delay = 1100;
        else if (game.state == Game::Move) delay = 320;
        else return;
        if (ms >= delay) {
            game.step();
            timer.restart();
        }
    }

public:
    Render(Window& t_window, Game& t_game) : w(t_window), game(t_game) {}

    void draw() {
        w.window.clear(w.background);
        if (game.state == Game::End) end.draw(w, game);
        else {
            board();
            panel();
        }
        w.text(game.message, 580, 570, 21, w.paper);
        draw_buttons();
        w.window.display();
    }

    void run() {
        while (w.window.isOpen()) {
            sf::Event event;
            while (w.window.pollEvent(event)) {
                if (event.type == sf::Event::Resized)
                    w.resize(event.size.width, event.size.height);
                if (event.type == sf::Event::Closed) {
                    w.window.close();
                    return;
                }
                if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2i pixel(event.mouseButton.x, event.mouseButton.y);
                    sf::Vector2f point = w.window.mapPixelToCoords(pixel);
                    click(int(point.x), int(point.y));
                }
            }
            update();
            draw();
        }
    }
};