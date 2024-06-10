#pragma once
#include <iostream>
#include <stdexcept>
#include <vector>
#include "../RoomLib/Attribute.h"

// Zwierzak ma wskaźnik na aktualnie 'założone ubranie'
// Będzie to potrzebne przy przebieraniu
// jeśli więcej - stworzyć ListOfAttributes<Clothes>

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
    bool sleeping = false;
    Attribute* current_clothes = nullptr;
public:
    Pet(std::string name, int money, int points, int hunger, int bored, int energy, int clean, bool sleeping, Attribute* clothes=nullptr);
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
    int get_sleeping() const noexcept;
    std::vector<int> get_status() const noexcept;

    void set_money(int money);
    void increase_points(int points) noexcept;
    void set_hunger(int food_points) noexcept;
    void set_bored(int play_points) noexcept;
    void set_energy(int sleep_points) noexcept;
    void set_clean(int clean_points) noexcept;
    void set_sleeping(bool sleeping) noexcept;

    Attribute* change_clothes(Attribute* new_clothes);
    Attribute get_clothes() const noexcept;
    Attribute* get_clothes_ptr() const noexcept;

};

