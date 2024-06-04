#include "Bedroom.h"

Bedroom:: Bedroom(const ListOfAttributes& a) : Room(a)
{
    name = "Bedroom";
}

void Bedroom::use_attribute(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    current_attribute = get_attribute();
    remove_attribute();
    pet.set_hunger(current_attribute.get_id());
}