#pragma once

class Game;

class State {
public:
    virtual ~State() = default;
    virtual void begin(Game& game) const;
    virtual void click(Game& game, int id) const = 0;
    virtual void step(Game& game) const;
    virtual int delay() const;
};

class MenuState : public State {
public:
    void click(Game& game, int id) const override;
};

class ReadyState : public State {
public:
    void begin(Game& game) const override;
    void click(Game& game, int id) const override;
};

class SpinState : public State {
public:
    void click(Game& game, int id) const override;
    void step(Game& game) const override;
    int delay() const override;
};

class MoveState : public State {
public:
    void click(Game& game, int id) const override;
    void step(Game& game) const override;
    int delay() const override;
};

class ChoiceState : public State {
public:
    void click(Game& game, int id) const override;
};

class BankState : public State {
public:
    void click(Game& game, int id) const override;
};

class SaleState : public State {
public:
    void click(Game& game, int id) const override;
};

class DoneState : public State {
public:
    void begin(Game& game) const override;
    void click(Game& game, int id) const override;
};

class EndState : public State {
public:
    void click(Game& game, int id) const override;
};