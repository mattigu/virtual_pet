#include "Pet.h"
#include <iostream>

Pet::Pet(std::string name, int money, int points, int hunger, int bored, int energy, int clean, bool sleeping, Attribute* clothes)
{
    if (money < 0)
        throw std::invalid_argument("Money cannot be negative.");
    if (points < 0)
        throw std::invalid_argument("Points cannot be negative.");
    if (hunger < 0)
        throw std::invalid_argument("Hunger cannot be negative.");
    if (bored < 0)
        throw std::invalid_argument("Bored cannot be negative.");
    if (energy < 0)
        throw std::invalid_argument("Energy cannot be negative.");
    if (clean < 0)
        throw std::invalid_argument("Clean cannot be negative.");

    this->name = name;
    this->money = money;
    this->points = points;
    this->hunger = hunger;
    this->bored = bored;
    this->energy = energy;
    this->clean = clean;
    this->sleeping = sleeping;
    this->current_clothes = clothes;
    update_level();
}

std::string Pet::get_name() const noexcept
{
    return name;
}

int Pet::get_money() const noexcept
{
    return money;
}

int Pet::get_points() const noexcept
{
    return points;
}

int Pet::get_level() const noexcept
{
    return level;
}

void Pet::update_level() noexcept
{
    level = points / 100;
}

int Pet::get_hunger() const noexcept
{
    return hunger;
}

int Pet::get_bored() const noexcept
{
    return bored;
}

int Pet::get_energy() const noexcept
{
    return energy;
}

int Pet::get_clean() const noexcept
{
    return clean;
}

int Pet::get_sleeping() const noexcept
{
    return sleeping;
}


std::vector<int> Pet::get_status() const noexcept
{
    return std::vector<int>{hunger, bored, energy, clean};
}

void Pet::set_money(int money)
{
    if (money > 0)
        this->money += money;
    else
    {
        if (-money > this->money)
            throw std::invalid_argument("Money cannot be negative");
        this->money += money;
    }
}

void Pet::increase_points(int points) noexcept
{
    this->points += points;
    update_level();
}

// These setters only allow the stat to be in range of <0, 100>
void Pet::set_hunger(int food_points) noexcept
{
    hunger = std::max(0, std::min(hunger + food_points, 100));
}

void Pet::set_bored(int play_points) noexcept
{
    bored = std::max(0, std::min(bored + play_points, 100));
}

void Pet::set_energy(int sleep_points) noexcept
{
    energy = std::max(0, std::min(energy + sleep_points, 100));
}

void Pet::set_clean(int clean_points) noexcept
{
    clean = std::max(0, std::min(clean + clean_points, 100));
}

void Pet::set_sleeping(bool sleeping) noexcept
{
    this->sleeping = sleeping;
}

Attribute* Pet::change_clothes(Attribute* new_clothes)
{
    Attribute* old_clothes = current_clothes;
    current_clothes = new_clothes;
    return old_clothes;
}

Attribute Pet::get_clothes() const noexcept
{
    return *current_clothes;
}

Attribute* Pet::get_clothes_ptr() const noexcept
{
    return current_clothes;
}