#pragma once
#include <string>
#include <vector>
#include "House.hpp"

class Player {
private:
    int money = 0;
    std::vector<int> debts;
public:
    std::string name;
    std::string job = "Безработный";
    int wealth_points = 0;
    int family_points = 0;
    int happiness_points = 0;
    int pos = 0;
    int salary = 0;
    int kids = 0;
    bool married = false;
    std::vector<House> houses;
    bool student = false;
    int number_of_educations = 0;

    Player(const std::string& t_name) {
        name = t_name;
    }

    int get_money() const { return money; }
    int get_debt_number() const { return int(debts.size()); }

    void set_job(const std::string& name_job, int new_salary) {
        job = name_job;
        salary = new_salary;
    }

    void receive_salary(int sal) {
        if (sal > 0) money += sal;
    }

    int get_debt_total() const {
        int total = 0;
        for (int debt : debts) total += debt;
        return total;
    }

    int get_debt(int debt_id) const {
        if (debt_id < 1 || debt_id > get_debt_number()) return 0;
        return debts[debt_id - 1];
    }

    int payment(int price) {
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

    bool debt_payment(int debt_id) {
        int debt = get_debt(debt_id);
        if (debt == 0 || money < debt) return false;
        money -= debt;
        debts.erase(debts.begin() + debt_id - 1);
        return true;
    }

    bool buy_house(const House& house) {
        if (house.price < 0) return false;
        payment(house.price);
        houses.push_back(house);
        wealth_points += house.points;
        return true;
    }

    bool sell_house(int id) {
        if (id < 0 || id >= int(houses.size())) return false;
        money += houses[id].sale_price();
        wealth_points -= houses[id].points;
        houses.erase(houses.begin() + id);
        return true;
    }

    int final_score() const {
        return money - get_debt_total() + 40000 * (wealth_points + happiness_points + family_points);
    }
};
