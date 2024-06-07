#include "Room.h"

Room::Room(const ListOfAttributes& a)
    : attributes_in_room(a) {}

Attribute* Room::get_attribute()
{
    // usuwany w destruktorze ListOfAttrbiutes
    return attributes_in_room.get_attribute();
}

// Room::~Room()
// {
// }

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
    //buy_items returns new Attribute()
    Attribute* new_attr = shop.buy_item(pet, name);
    attributes_in_room.add(new_attr);
}
