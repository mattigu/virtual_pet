#include "Bathroom.h"

Bathroom:: Bathroom(const ListOfAttributes& a) : Room(a)
{
    name = "Bathroom";
}

void Bathroom::use_attribute(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    current_attribute = get_attribute();
    remove_attribute();
    pet.set_hunger(current_attribute.get_points());
}