#include "Playroom.h"

Playroom:: Playroom(std::vector<Attribute*>& inventory) : Room(inventory)
{
    name = "Playroom";
    play_minigame = false;
    current_game = "None";
}

bool Playroom::get_status() //czy w grze czy nie
{
    return play_minigame;
}

void Playroom::set_status()
{
    play_minigame = !play_minigame;
}

std::string Playroom::get_minigame()
{
    return current_game;
}

void Playroom::use_attribute(Pet& pet)
{
    // Attribute Minigame ("Name", points, (cost- i tak nie ważny))
    Attribute current_attribute = get_attribute();
    pet.set_bored(current_attribute.get_points());
    current_game = current_attribute.get_name();
    set_status();
    //w Game sprawdzenie statusu jeśli true - to przełączenie gry,
    // na koniec set_status
}