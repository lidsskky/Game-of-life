#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>
#include <algorithm>
#include "lib/json.hpp"
#include "ERROR.hpp"

using Json = nlohmann::json;

inline sf::Color color(const Json& rgb) {
    if (!rgb.is_array() || rgb.size() != 3) throw SettingsError();
    for (const auto& n : rgb)
        if (!n.is_number_integer() || n < 0 || n>255) throw SettingsError();
    return sf::Color(rgb[0].get<int>(), rgb[1].get<int>(), rgb[2].get<int>());
}

class Window {
private:
    sf::Font font;

public:
    sf::RenderWindow window;
    Json data;
    sf::Color background, ink, accent;
    sf::Color paper, rose;
    sf::Color players[4];
    int wheel_size;

    Window() {
        std::ifstream file("Road.json");
        if (!file) throw FileError();
        data = Json::parse(file);
        background = color(data.at("background"));
        ink = color(data.at("ink"));
        accent = color(data.at("accent"));
        paper = color(data.at("paper"));
        rose = color(data.at("rose"));
        for (int i = 0; i < 4; i++) {
            players[i] = color(data.at("players").at(i));
        }
        if (data.at("wheel") != 5 && data.at("wheel") != 10) throw SettingsError();
        wheel_size = data.at("wheel").get<int>();
        std::string file_name = data.at("font").get<std::string>();
        if (!font.loadFromFile(file_name)) throw FontError();

        sf::VideoMode screen = sf::VideoMode::getDesktopMode();

        float scale_x = screen.width * 0.95f / 1160;
        float scale_y = screen.height * 0.85f / 700;
        float scale = std::min(scale_x, scale_y);
        unsigned width = unsigned(1160 * scale);
        unsigned height = unsigned(700 * scale);
        window.create(sf::VideoMode(width, height), "Road");
        resize(window.getSize().x, window.getSize().y);
        window.setFramerateLimit(60);
    }

    void resize(unsigned width, unsigned height) {
        if (width == 0 || height == 0) return;
        float scale = std::min(width / 1160.f, height / 700.f);
        sf::View view;
        view.setCenter(580, 350);
        view.setSize(width / scale, height / scale);
        window.setView(view);
    }

    void box(int x, int y, int w, int h, sf::Color fill) {
        sf::RectangleShape rect(sf::Vector2f(w, h));
        rect.setPosition(x, y);
        rect.setFillColor(fill);
        window.draw(rect);
    }

    void circle(int x, int y, int radius, sf::Color fill) {
        sf::CircleShape shape(radius, 60);
        shape.setPosition(x - radius, y - radius);
        shape.setFillColor(fill);
        window.draw(shape);
    }

    void text(const std::string& s, int x, int y, int size, sf::Color fill, int width = 1100) {
        sf::Text label;
        label.setFont(font);
        label.setString(sf::String::fromUtf8(s.begin(), s.end()));
        label.setCharacterSize(size);
        label.setFillColor(fill);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
        if (bounds.width > width) {
            float scale = width / bounds.width;
            label.setScale(scale, scale);
        }
        label.setPosition(x, y);
        window.draw(label);
    }
};
