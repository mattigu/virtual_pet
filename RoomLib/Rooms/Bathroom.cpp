#include "Bathroom.h"

Bathroom:: Bathroom(const ListOfAttributes& a) : Room(a)
{
    name = "Bathroom";
    shop = Shop(name);
}

void Bathroom::use_attribute(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    Attribute* current_attribute = get_attribute();
    remove_attribute();
    pet.set_clean((*current_attribute).get_points());
    // delete current_attribute;
}