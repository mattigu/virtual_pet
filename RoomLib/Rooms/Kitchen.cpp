#include "Kitchen.h"

Kitchen:: Kitchen(const ListOfAttributes& a) : Room(a)
{
    name = "Kitchen";
}

void Kitchen::use_special_method(Pet& pet)
{
    //pobierz attribute
    //usuń attribute z listy
    //zwiększ wskaźniki zwierzaka w zależności od atrybutu
    current_attribute = get_attribute();
    remove_attribute();
    pet.increase_hunger(current_attribute.get_id());
}