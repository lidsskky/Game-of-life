#include <algorithm>
#include "Game.hpp"

const MenuState menu_state;
const ReadyState ready_state;
const SpinState spin_state;
const MoveState move_state;
const ChoiceState choice_state;
const BankState bank_state;
const SaleState sale_state;
const DoneState done_state;
const EndState end_state;

Game::Game(int t_maximum) {
    if (t_maximum != 5 && t_maximum != 10) throw SettingsError();
    maximum = t_maximum;
    menu();
}

int Game::get_size() const { return int(players.size()); }
const Board& Game::get_board() const { return board; }

const Player& Game::get_player(int i) const {
    if (i < 0 || i >= get_size()) throw IndexOutOfRange();
    return players[i];
}

Player& Game::player() {
    if (curr < 0 || curr >= get_size()) throw IndexOutOfRange();
    return players[curr];
}

void Game::menu() {
    players.clear();
    curr = 0;
    number = 0;
    steps = 0;
    change_state(menu_state);
    message = "Сколько человек будут играть?";
    options = { "2 игрока", "3 игрока", "4 игрока" };
}

void Game::change_state(const State& next) {
    state = &next;
    state->begin(*this);
}

void Game::click(int id) {
    if (id < 0 || id >= int(options.size())) return;
    state->click(*this, id);
}

void Game::step() {
    state->step(*this);
}

int Game::delay() const { return state->delay(); }
bool Game::is_menu() const { return state == &menu_state; }
bool Game::is_spinning() const { return state == &spin_state; }
bool Game::is_end() const { return state == &end_state; }

void Game::start_moving() {
    options.clear();
    change_state(move_state);
}

void Game::move_one_cell() {
    Player& p = player();
    p.pos++;
    steps--;
    std::string type = board.get_cell(p.pos).get_type();

    if (type == "fork") {
        choice();
        return;
    }
    p.receive_salary(p.salary);
    if (steps > 0) return;
    if (type == "action") choice();
    else event(type);
}

void Game::start_game(int count) {
    for (int i = 1; i <= count; i++) {
        players.push_back(Player("Игрок " + std::to_string(i)));
    }
    ready();
}

void Game::open_service(int id) {
    previous_state = state;
    if (id == 1 && player().get_debt_number() > 0) {
        debt_id = 1;
        bank();
    }
    else sale();
}

void Game::spin() {
    number = wheel.spin(maximum);
    int left = board.finish() - player().pos;
    steps = std::min(number, left);
    change_state(spin_state);
    options.clear();
    message = "Колесо вращается…";
}

void Game::bank_click(int id) {
    if (id == 0) {
        close_bank();
        return;
    }
    if (id == 1) player().debt_payment(debt_id);
    else debt_id++;

    int count = player().get_debt_number();
    if (debt_id > count) debt_id = 1;
    if (count == 0) close_bank();
    else bank();
}

void Game::sale_click(int id) {
    if (id == 0) message = "Жильё осталось у тебя";
    else {
        player().sell_house(id - 1);
        message = "Продано! " + options[id];
    }
    change_state(*previous_state);
}

void Game::turn_options(const std::string& action) {
    options = { action };
    if (player().get_debt_number() > 0) options.push_back("Кредиты");
    if (!player().houses.empty()) options.push_back("Продать жильё");
}

void Game::ready() {
    number = 0;
    message = "Ходит " + player().name;
    change_state(ready_state);
}

void Game::bank() {
    change_state(bank_state);
    int debt = player().get_debt(debt_id);
    int count = player().get_debt_number();
    message = "Кредит " + std::to_string(debt_id) + " из " + std::to_string(count) + ": " + rub(debt);
    options = { "Вернуться", "Погасить", "Следующий кредит" };
    if (player().get_money() < debt)
        options[1] = "Недостаточно средств";
}

void Game::close_bank() {
    message = "Остаток долга " + rub(player().get_debt_total());
    change_state(*previous_state);
}

void Game::sale() {
    change_state(sale_state);
    message = "Какое жильё хочешь продать?";
    options = { "Вернуться" };
    for (const House& h : player().houses)
        options.push_back(h.name + " за " + rub(h.sale_price()));
}

void Game::next_player() {
    for (int i = 0; i < get_size(); i++) {
        curr++;
        if (curr == get_size()) curr = 0;
        if (!board.is_finish(player().pos)) {
            ready();
            return;
        }
    }
    finish_game();
}

void Game::finish_game() {
    change_state(end_state);

    for (int i = 0; i < get_size(); i++) {
        for (int j = i + 1; j < get_size(); j++) {
            if (players[i].final_score() < players[j].final_score())
                std::swap(players[i], players[j]);
        }
    }
    message = "Довольны ли вы прожитой жизнью?";
    options = { "Сыграть ещё раз" };
}

void Game::event(const std::string& type) {
    Player& p = player();
    int n = wheel.spin(10);
    if (type == "end") message = "Пенсия! Твой результат    " + rub(p.final_score());
    if (type == "bonus") {
        if (n <= 4) {
            message = "Премия!  +100 000";
            p.receive_salary(100000);
        }
        else if (n <= 7 || p.pos < 5) {
            message = "День рождения!  +50 000 и +1 счастье";
            p.receive_salary(50000);
            p.happiness_points++;
        }
        else {
            message = "Бесплатные курсы!  +10 000 к зарплате";
            p.salary += 10000;
        }
    }
    if (type == "loss") {
        if (n <= 2 && p.married) {
            message = "Развод. Семья −1, счастье −1";
            p.married = false;
            p.family_points--;
            p.happiness_points--;
        }
        else if (n <= 5) {
            message = "Штраф за парковку −30 000";
            pay(30000);
        }
        else if (n <= 8) {
            message = "Повышение налогов −60 000";
            pay(60000);
        }
        else {
            message = "Авария −100 000, счастье −1";
            pay(100000);
            p.happiness_points--;
        }
    }
    change_state(done_state);
}

void Game::show_loan(int loan) {
    if (loan > 0) message += "     Новый кредит " + rub(loan);
}

void Game::pay(int cost) {
    int loan = player().payment(cost);
    show_loan(loan);
}

void Game::buy_house(const House& house) {
    Player& p = player();
    int old_debt = p.get_debt_total();
    p.buy_house(house);
    show_loan(p.get_debt_total() - old_debt);
}

void Game::choice(int id) {
    Player& p = player();
    bool ask = (id == -1);

    if (ask) change_state(choice_state);
    else message = options[id];

    switch (p.pos) {
    case 1:
        if (ask) {
            message = "Высшее образование или первая работа? На вуз банк выдаст кредит.";
            options = { "Вуз: -200 000", "Курьер Яндекс Доставки: Зарплата 25 000" };
        }
        else if (id == 0) {
            p.student = true;
            p.set_job("Студент", 0);
            pay(200000);
        }
        else p.set_job("Курьер Яндекс Доставки", 25000);
        break;

    case 2:
        if (ask) {
            message = "Друзья зовут на фестиваль, но есть и подработка. Что выберешь?";
            options = { "Фестиваль: +1 счастье", "Подработка: +10 000" };
        }
        else if (id == 0) p.happiness_points++;
        else p.receive_salary(10000);
        break;

    case 5:
        if (ask) {
            message = "Выбери профессию и зарплату за шаг";
            if (p.student) options = { "Учитель   Зарплата 50 000 и +1 счастье", "Инженер   Зарплата 70 000" };
            else options = { "Кассир Ростикса   Зарплата 30 000 и +1 счастье", "Бухгалтер   Зарплата 50 000" };
            break;
        }
        if (p.student) {
            if (id == 0) p.set_job("Учитель", 50000);
            else p.set_job("Инженер", 70000);
            p.student = false;
            p.number_of_educations++;
        }
        else {
            if (id == 0) p.set_job("Кассир Ростикса", 30000);
            else p.set_job("Бухгалтер", 50000);
        }
        if (id == 0) p.happiness_points++;
        break;

    case 7:
        if (ask) {
            message = "Тебя пригласили на стажировку";
            options = { "Стажировка: +5 000 к зп", "Отказаться и пойти гулять: +1 очко счастья" };
        }
        else if (id == 0) p.salary += 5000;
        else p.happiness_points++;
        break;

    case 9:
        if (ask) {
            message = "Отпуск или второй язык?";
            options = { "Отпуск 30 000: +1 счастье", "Язык 20 000 : +10 000 за шаг", "Сохранить деньги" };
        }
        else if (id == 0) {
            pay(30000);
            p.happiness_points++;
        }
        else if (id == 1) {
            pay(20000);
            p.salary += 10000;
        }
        break;

    case 13:
        if (ask) {
            message = "Свадьба или учёба?";
            if (p.number_of_educations > 0) message = "Свадьба или второе образование?";
            options = { "Свадьба 100 000: +1 семья", "Учёба: -300 000" };
        }
        else if (id == 0) {
            pay(100000);
            p.married = true;
            p.family_points++;
        }
        else {
            pay(300000);
            p.number_of_educations++;
        }
        break;

    case 14:
        if (ask) {
            message = "Ты нашел нефть";
            options = { "Сохранить: +2 к богатству", "Продать за 80 000" };
        }
        else if (id == 0) p.wealth_points += 2;
        else p.receive_salary(80000);
        break;

    case 15:
        if (ask) {
            message = "Хочешь сменить работу?";
            if (p.number_of_educations == 2)
                options = { "Профессор   Зарплата 120 000", "Космонавт   Зарплата 100 000 и +1 счастье" };
            else options = { "Темщик   Зарплата 40 000 и +1 счастье", "Остаться на своей работе" };
        }
        else if (p.number_of_educations == 2) {
            if (id == 0) p.set_job("Профессор", 120000);
            else {
                p.set_job("Космонавт", 100000);
                p.happiness_points++;
            }
        }
        else if (id == 0) {
            p.set_job("Темщик", 40000);
            p.happiness_points++;
        }
        break;

    case 17:
        if (ask) {
            message = "Пора бы и съехать";
            options = { "Вилла 500 000: +3 богатство", "Квартира 200 000: +1 богатство", "Коробка: бесплатно" };
        }
        else if (id == 0) buy_house(House("Вилла", 500000, 3));
        else if (id == 1) buy_house(House("Квартира", 200000, 1));
        break;

    case 19:
        if (ask) {
            message = "Как проведёшь длинные выходные?";
            options = { "Встреча с родными: +2 к семье", "Поход с друзьями: +2 к счастью" };
        }
        else if (id == 0) p.family_points += 2;
        else p.happiness_points += 2;
        break;

    case 21:
        if (ask) {
            message = "Ребёнок или повышение квалификации?";
            options = { "Ребёнок 50 000: +1 семья", "Повышение: +20 000 за шаг" };
        }
        else if (id == 0) child();
        else p.salary += 20000;
        break;

    case 23:
        if (ask) {
            message = "Что насчёт ребёнка?";
            options = { "Ребёнок 50 000: +1 семья", "Не сейчас" };
        }
        else if (id == 0) child();
        break;

    case 25:
        if (ask) {
            message = "Отпуск или ещё один дом?";
            options = { "Отпуск 100 000: +1 счастье", "Дом 300 000: +1 богатство", "Сохранить деньги" };
        }
        else if (id == 0) {
            pay(100000);
            p.happiness_points++;
        }
        else if (id == 1) buy_house(House("Дом", 300000, 1));
        break;

    case 26:
        if (ask) {
            message = "Может ребёнка?";
            options = { "Ребёнок 50 000: +1 семья", "Нет спасибо" };
        }
        else if (id == 0) child();
        break;

    case 27:
        if (ask) {
            message = "Коллеги готовят подарок к выходу на пенсию";
            options = { "Путешествие: +2 к счастью", "Премия: +20 000" };
        }
        else if (id == 0) p.happiness_points += 2;
        else p.receive_salary(20000);
        break;

    default: throw IndexOutOfRange();
    }

    if (ask) return;
    if (board.get_cell(p.pos).get_type() == "fork") p.receive_salary(p.salary);
    if (steps == 0) change_state(done_state);
    else start_moving();
}

void Game::child() {
    pay(50000);
    player().kids++;
    player().family_points++;
}
