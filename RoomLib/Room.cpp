#include "Room.h"

Room::Room(std::vector<Attribute*>& inventory) : attributes_in_room(ListOfAttributes({inventory}))
{
    //attributes_in_room = a;
    //shop = Shop(name);

}

std::string Room::get_name()
{
    return name;
}

Attribute Room::get_attribute()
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
    if (attributes_in_room.full() == false)
    {
        Attribute* new_attr = shop.buy_item(pet, name);
        if(new_attr != nullptr)
        {
            attributes_in_room.add(new_attr);
        }
    }

}

void Room::add_item(Attribute* item)
{
    attributes_in_room.add(item);
}

std::vector<Attribute*>::iterator Room::items_begin_it()
{
    return attributes_in_room.begin();
}
std::vector<Attribute*>::iterator Room::items_end_it()
{
    return attributes_in_room.end();
}

std::map<std::string, Attribute>::iterator Room::shop_begin_it()
{
    return shop.begin();
}
std::map<std::string, Attribute>::iterator Room::shop_end_it()
{
    return shop.end();
}