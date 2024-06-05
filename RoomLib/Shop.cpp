#include "Shop.h"
#include "../RoomLib/Rooms/Kitchen.h"
#include "../RoomLib/Rooms/Bathroom.h"
#include "../RoomLib/Rooms/Wardrobe.h"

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
    }

    if (Bathroom* bathroom = dynamic_cast <Bathroom*> (&room))
    {
        itemList["white_soap"] = Attribute("white soap", 15, 10);
        itemList["pink_soap"] = Attribute("pink soap", 20, 15);
        itemList["purple_soap"] = Attribute("purple soap", 30, 30);
        itemList["green_soap"] = Attribute("green soap", 25, 10);
        itemList["blue_soap"] = Attribute("blue soap", 20, 25);
        itemList["yellow_soap"] = Attribute("yellow soap", 35, 35);
        itemList["orange_soap"] = Attribute("orange soap", 10, 10);
        itemList["red_soap"] = Attribute("red soap", 25, 20);
    }

    if (Wardrobe* wardrobe = dynamic_cast <Wardrobe*> (&room))
    {
        itemList["t-shirt"] = Attribute("t-shirt", 15, 10);
        itemList["dress"] = Attribute("dress", 20, 15);
        itemList["skirt"] = Attribute("skirt", 30, 30);
        itemList["hoodie"] = Attribute("hoodie", 25, 10);
        itemList["jacket"] = Attribute("jacket", 20, 25);
        itemList["shirt"] = Attribute("shirt", 35, 35);
        itemList["hat"] = Attribute("hat", 10, 10);
        itemList["shoes"] = Attribute("shoes", 25, 20);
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