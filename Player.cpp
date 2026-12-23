#include "Player.hpp"

Player::Player(const std::string& t_name) {
    name = t_name;
}

int Player::get_money() const { return money; }
int Player::get_debt_number() const { return int(debts.size()); }

void Player::set_job(const std::string& name_job, int new_salary) {
    job = name_job;
    salary = new_salary;
}

void Player::receive_salary(int sal) {
    if (sal > 0) money += sal;
}

int Player::get_debt_total() const {
    int total = 0;
    for (int debt : debts) total += debt;
    return total;
}

int Player::get_debt(int debt_id) const {
    if (debt_id < 1 || debt_id > get_debt_number()) return 0;
    return debts[debt_id - 1];
}

int Player::payment(int price) {
    if (price <= 0) return 0;
    if (money >= price) {
        money -= price;
        return 0;
    }

    int loan = price - money;
    debts.push_back(loan);
    money = 0;
    return loan;
}

bool Player::debt_payment(int debt_id) {
    int debt = get_debt(debt_id);
    if (debt == 0 || money < debt) return false;
    money -= debt;
    debts.erase(debts.begin() + debt_id - 1);
    return true;
}

bool Player::buy_house(const House& house) {
    if (house.price < 0) return false;
    payment(house.price);
    houses.push_back(house);
    wealth_points += house.points;
    return true;
}

bool Player::sell_house(int id) {
    if (id < 0 || id >= int(houses.size())) return false;
    money += houses[id].sale_price();
    wealth_points -= houses[id].points;
    houses.erase(houses.begin() + id);
    return true;
}

int Player::final_score() const {
    return money - get_debt_total() + 40000 * (wealth_points + happiness_points + family_points);
}