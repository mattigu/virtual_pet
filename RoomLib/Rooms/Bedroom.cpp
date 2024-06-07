#include "Bedroom.h"

Bedroom:: Bedroom(std::vector<Attribute*>& inventory) : Room(inventory)
{
    name = "Bedroom";
    is_sleeping = false;
}


void Bedroom::use_attribute(Pet& pet)
{

    is_sleeping = pet.get_sleeping();
    is_sleeping = !is_sleeping;
    pet.set_sleeping(is_sleeping); //ustawiam stan przeciwny do obecnego
}
