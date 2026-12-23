#include <iostream>
#include "Render.hpp"

int main(){
    Window window;
    Game game(window.wheel_size);
    Render render(window, game);
    render.run();
    return 0;
}
