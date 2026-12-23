#pragma once
#include <SFML/Graphics.hpp>
#include "lib/json.hpp"
#include <string>

using Json = nlohmann::json;

sf::Color color(const Json& rgb);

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

    Window();

    void resize(unsigned width, unsigned height);

    void box(int x, int y, int w, int h, sf::Color fill);

    void circle(int x, int y, int radius, sf::Color fill);

    void text(const std::string& s, int x, int y, int size, sf::Color fill, int width = 1100);
};
