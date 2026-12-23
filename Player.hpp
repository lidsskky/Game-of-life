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

    Player(const std::string& t_name);

    int get_money() const;
    int get_debt_number() const;

    void set_job(const std::string& name_job, int new_salary);

    void receive_salary(int sal);

    int get_debt_total() const;

    int get_debt(int debt_id) const;

    int payment(int price);

    bool debt_payment(int debt_id);

    bool buy_house(const House& house);

    bool sell_house(int id);

    int final_score() const;
};
