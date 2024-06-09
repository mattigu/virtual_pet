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
    if(pet.get_sleeping()!=true)
    {
        Attribute* current_attribute = get_attribute_pointer();
        pet.set_hunger((*current_attribute).get_points());
        remove_attribute(true);
    }

}
