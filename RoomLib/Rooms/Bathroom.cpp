#include "Bathroom.h"

Bathroom::Bathroom(std::vector<Attribute*>& inventory) : Room(inventory)
{
    name = "Bathroom";
    shop = Shop(name);
}

void Bathroom::use_attribute(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    if(pet.get_sleeping()!=true)
    {
        Attribute* current_attribute = get_attribute_pointer();
        pet.set_clean((*current_attribute).get_points());
        remove_attribute(true);
    }
}
