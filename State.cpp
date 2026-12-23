#include "State.hpp"
#include "Game.hpp"

void State::begin(Game&) const {}
void State::step(Game&) const {}
int State::delay() const { return 0; }

//id = 0 1 2, игноки = 2 3 4
void MenuState::click(Game& game, int id) const {
    game.start_game(id + 2);
}

void ReadyState::begin(Game& game) const {
    game.turn_options("Крутить колесо");
}

void ReadyState::click(Game& game, int id) const {
    if (id == 0) game.spin();
    else game.open_service(id);
}

void SpinState::click(Game&, int) const {}

int SpinState::delay() const { return 1100; }

void SpinState::step(Game& game) const {
    game.message = "Выпало " + std::to_string(game.number);
    game.start_moving();
}

void MoveState::click(Game&, int) const {}

int MoveState::delay() const { return 320; }

void MoveState::step(Game& game) const {
    game.move_one_cell();
}

void ChoiceState::click(Game& game, int id) const {
    game.choice(id);
}

void BankState::click(Game& game, int id) const {
    game.bank_click(id);
}

void SaleState::click(Game& game, int id) const {
    game.sale_click(id);
}

void DoneState::begin(Game& game) const {
    game.turn_options("Завершить ход");
}

void DoneState::click(Game& game, int id) const {
    if (id == 0) game.next_player();
    else game.open_service(id);
}

void EndState::click(Game& game, int) const {
    game.menu();
}
