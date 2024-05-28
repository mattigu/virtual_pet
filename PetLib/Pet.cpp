#include "Pet.h"
#include <iostream>

Pet::Pet(std::string name, int money, int points, int hunger, int bored, int energy, int clean)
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

void Pet::increase_money(int money) noexcept
{
    this->money += money;
}

void Pet::decrease_money(int money)
{
    if (money > this->money)
        throw std::invalid_argument("Money cannot be negative");
    this->money -= money;
}

void Pet::increase_points(int points) noexcept
{
    this->points += points;
    update_level();
}

void Pet::increase_hunger(int food_points) noexcept
{
    hunger = std::min(100, hunger + food_points);
}

void Pet::increase_bored(int game_points) noexcept
{
    bored = std::min(100, bored + game_points);
}

void Pet::increase_energy(int sleep_points) noexcept
{
    energy = std::min(100, energy + sleep_points);
}

void Pet::increase_clean(int clean_points) noexcept
{
    clean = std::min(100, clean + clean_points);
}

void Pet::decrease_status(int points) noexcept
{
    hunger = std::max(0, hunger - points);
    bored = std::max(0, bored - points);
    energy = std::max(0, energy - points);
    clean = std::max(0, clean - points);
}

void Pet::decrease_status_except_energy(int points) noexcept
{
    hunger = std::max(0, hunger - points);
    bored = std::max(0, bored - points);
    clean = std::max(0, clean - points);
}

void Pet::decrease_status_except_bored(int points) noexcept
{
    hunger = std::max(0, hunger - points);
    energy = std::max(0, energy - points);
    clean = std::max(0, clean - points);
}