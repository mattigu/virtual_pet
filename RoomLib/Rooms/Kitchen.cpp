#include "Kitchen.h"

Kitchen::Kitchen(std::vector<Attribute*>& inventory) : Room(inventory)
{
    name = "Kitchen";
    shop = Shop(name);
}

void Kitchen::use_attribute(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    Attribute* current_attribute = get_attribute();
    remove_attribute();
    pet.set_hunger((*current_attribute).get_points());
    // delete current_attribute;
}
