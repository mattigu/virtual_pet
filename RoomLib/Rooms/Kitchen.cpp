#include "Kitchen.h"

Kitchen:: Kitchen(const ListOfAttributes& a) : Room(a)
{
    name = "Kitchen";
}

void Kitchen::use_attribute(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    current_attribute = get_attribute();
    remove_attribute();
    pet.set_hunger(current_attribute.get_points());
}