#include "Shop.h"
#include "../RoomLib/Rooms/Kitchen.h"

Shop::Shop(Room& room)
{
    if (Kitchen* kitchen = dynamic_cast <Kitchen*> (&room))
    {
        itemList["apple"] = Attribute("apple", 15, 10);
        itemList["banana"] = Attribute("banana", 20, 15);
        itemList["pizza"] = Attribute("pizza", 30, 30);
        itemList["ice_cream"] = Attribute("ice cream", 25, 10);
        itemList["donut"] = Attribute("donut", 20, 25);
        itemList["burger"] = Attribute("burger", 35, 35);
        itemList["milkshake"] = Attribute("milkshake", 10, 10);
        itemList["cake"] = Attribute("cake", 25, 20);
        it = itemList.find("apple");
        this->room = "Kitchen";
    }

}

Attribute* Shop::get_item(std::string name)
{
    it = itemList.find(name);
    if (it != itemList.end())
    {
        Attribute item = it->second;
        return new Attribute(item.get_name(), item.get_price(), item.get_points());
    }
    throw std::invalid_argument("Item does not exist.");
}

Attribute* Shop::buy_item(Pet& pet, std::string name)
{
    it = itemList.find(name);
    if (it != itemList.end())
    {
        Attribute item = it->second;
        int price = item.get_price();
        int money = pet.get_money();
        if (price > money) {
            throw std::invalid_argument("Not enough money to buy this product.");
        }
        pet.set_money(-price);
        return new Attribute(item.get_name(), item.get_price(), item.get_points());
    }
    throw std::invalid_argument("Item does not exist.");
}

int Shop::size() const noexcept
{
    return itemList.size();
}