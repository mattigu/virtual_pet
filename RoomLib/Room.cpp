#include "Room.h"

Room::Room(const ListOfAttributes& a)
    : attributes_in_room(a)
{
    //attributes_in_room = a;
    //shop = Shop(name);
}

Attribute Room::get_attribute()
{
    return attributes_in_room.get_attribute();
}

void Room::remove_attribute()
{
    attributes_in_room.remove();
}

void Room::next()
{
    attributes_in_room.next();
}
void Room::prev()
{
    attributes_in_room.prev();
}

void Room::buy_attribute(Pet& pet, std::string name)
{
    Attribute* new_attr = shop.buy_item(pet, name);
    attributes_in_room.add(*new_attr);
}
