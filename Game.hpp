#pragma once
#include "Player.hpp"
#include "Board.hpp"
#include "Wheel.hpp"
#include "Money.hpp"

class Game {
public:
    enum State { Menu, Ready, Spin, Move, Choice, Bank, Sale, Done, End };
    State state = Menu;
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
    State previous_state = Ready;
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

private:
    void start_game(int count);

    void turn_click(int id);

    void spin();

    void bank_click(int id);

    void sale_click(int id);

    void turn_options();

    void ready();

    void done();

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
