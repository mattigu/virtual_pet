#include "Room.h"

Room::Room(std::vector<Attribute*>& inventory) : attributes_in_room(ListOfAttributes({inventory}))
{
    //attributes_in_room = a;
    //shop = Shop(name);

}

Attribute* Room::get_attribute()
{
    // usuwany w destruktorze ListOfAttrbiutes
    return attributes_in_room.get_attribute();
}

Attribute* Room::get_attribute_pointer()
{
    return attributes_in_room.get_pointer();
}

void Room::remove_attribute(bool del)
{
    attributes_in_room.remove(del);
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

void Room::add_item(Attribute* item)
{
    attributes_in_room.add(item);
}

// void Room::buy_item()
// {
// //
// }