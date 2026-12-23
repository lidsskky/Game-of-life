#pragma once
#include "Player.hpp"
#include "Board.hpp"
#include "Wheel.hpp"
#include "Money.hpp"
#include "State.hpp"

class Game {
public:
    int curr = 0; //Номер игрока начиная с 0
    int number = 0; //Выпало
    int steps = 0; //Осталось пройти за этот ход
    int maximum;
    std::string message;
    std::vector<std::string> options;

private:
    Wheel wheel;
    Board board;
    std::vector<Player> players;
    const State* state = nullptr;
    const State* previous_state = nullptr;
    int debt_id = 1;

public:
    Game(int t_maximum = 5);

    int get_size() const;
    const Board& get_board() const;
    const Player& get_player(int i) const;

    Player& player();
    void menu();
    void step();
    void click(int id);

    bool is_menu() const;
    bool is_spinning() const;
    bool is_end() const;
    int delay() const;

private:
    friend class MenuState;
    friend class ReadyState;
    friend class SpinState;
    friend class MoveState;
    friend class ChoiceState;
    friend class BankState;
    friend class SaleState;
    friend class DoneState;
    void change_state(const State& next);
    void start_game(int count);
    void open_service(int id);
    void spin();
    void start_moving();
    void move_one_cell();
    void bank_click(int id);
    void sale_click(int id);
    void turn_options(const std::string& action);
    void ready();
    void bank();
    void close_bank();
    void sale();
    void next_player();
    void finish_game();
    void event(const std::string& type);
    void show_loan(int loan);
    void pay(int cost);
    void buy_house(const House& house);
    void choice(int id = -1);
    void child();
};
