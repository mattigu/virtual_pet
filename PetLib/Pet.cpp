#include "Pet.h"
#include <iostream>

Pet::Pet(std::string name, int money, int points, int hunger, int bored, int energy, int clean, bool sleeping)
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
    this->current_clothes = nullptr;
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

void Pet::set_hunger(int food_points) noexcept
{
    if (food_points < 0)
        hunger = std::max(0, hunger + food_points);
    else
        hunger = std::min(100, hunger + food_points);

    // this also works
    // hunger = std::max(0, std::min(hunger + food_points, 100));
}

void Pet::set_bored(int play_points) noexcept
{
    if (play_points < 0)
        bored = std::max(0, bored + play_points);
    else
        bored = std::min(100, bored + play_points);
}

void Pet::set_energy(int sleep_points) noexcept
{
    if (sleep_points < 0)
        energy = std::max(0, energy+ sleep_points);
    else
        energy = std::min(100, energy + sleep_points);
}

void Pet::set_clean(int clean_points) noexcept
{
    if (clean_points < 0)
        clean = std::max(0, clean + clean_points);
    else
        clean = std::min(100, clean + clean_points);
}

void Pet::set_sleeping(bool sleeping) noexcept
{
    this->sleeping = sleeping;
}

Attribute* Pet::change_clothes(Attribute& new_clothes)
{
    Attribute* old_clothes = current_clothes;
    current_clothes = &new_clothes;
    return old_clothes;
}

Attribute Pet::get_clothes() const noexcept
{

    return Attribute(*current_clothes);
}