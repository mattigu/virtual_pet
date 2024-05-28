#pragma once
#include <iostream>
#include <stdexcept>

class Pet
{
private:
    std::string name = "MyPet";
    int money = 0;
    int points = 0;
    int level = 0;
    int hunger = 0; // 0 - very hungry, 100 - not hungry
    int bored = 0; // 0 - very bored, 100 - not bored
    int energy = 0; // 0 - no energy, 100 - full of energy
    int clean = 0; // 0 - dirty, 100 - clean
public:
    Pet(std::string name, int money, int points, int hunger, int bored, int energy, int clean);
    Pet() = default;
    ~Pet() = default;

    std::string get_name() const noexcept;
    int get_money() const noexcept;
    int get_points() const noexcept;
    int get_level() const noexcept;
    void update_level() noexcept;
    int get_hunger() const noexcept;
    int get_bored() const noexcept;
    int get_energy() const noexcept;
    int get_clean() const noexcept;

    void increase_money(int money) noexcept;
    void decrease_money(int money);
    void increase_points(int points) noexcept;
    void increase_hunger(int food_points) noexcept;
    void increase_bored(int game_points) noexcept;
    void increase_energy(int sleep_points) noexcept;
    void increase_clean(int clean_points) noexcept; 
    void decrease_status(int points) noexcept;
    void decrease_status_except_energy(int points) noexcept; // call while pet is sleeping
    void decrease_status_except_bored(int points) noexcept; // call while pet is playing

};

