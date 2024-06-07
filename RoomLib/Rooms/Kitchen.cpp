#include "Kitchen.h"

Kitchen:: Kitchen(const ListOfAttributes& a) : Room(a)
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

// void Kitchen::buy_attribute(Pet& pet, std::string name)
// {
//     Attribute* new_attr = shop.buy_item(pet, name);
//     attributes_in_room.add(*new_attr);
// }