#include "Room.h"

Room::Room(const ListOfAttributes& a)
{
    attributes_in_room = a;
    //this->name = "Room";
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