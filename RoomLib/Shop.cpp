#include "Shop.h"
#include "../RoomLib/Attributes/Food.h"
#include "../RoomLib/Rooms/Kitchen.h"

Shop::Shop(Room& room)
{
    if (Kitchen* kitchen = dynamic_cast <Kitchen*> (&room))
    {
        Food apple = Food("apple", 1, "../images/items/apple.bmp", 10, 10);
        items = ListOfAttributes(apple);
        items.add(Food("banana", 2, "../images/items/banana.bmp", 15, 15));
        items.add(Food("pizza", 3, "../images/items/pizza.bmp", 30, 30));
        items.add(Food("ice cream", 4, "../images/items/ice_cream.bmp", 20, 20));
        items.add(Food("donut", 5, "../images/items/donut.bmp", 25, 25));
        items.add(Food("burger", 6, "../images/items/burger.bmp", 35, 35));
        items.add(Food("milkshake", 7, "../images/items/milkshake.bmp", 10, 10));
        items.add(Food("cake", 8, "../images/items/cake.bmp", 20, 20));
    }

}

Shop::Shop()
{
    Attribute apple = Attribute("apple", 1, "../images/items/apple.bmp", 10);
    items = ListOfAttributes(apple);
}

Attribute* Shop::get_item() noexcept 
{
   return new Attribute(items.get_attribute());
}

void Shop::next_item() noexcept
{
    items.next();
}

void Shop::previous_item() noexcept
{
    items.prev();
}

Attribute* Shop::buy_item(Pet& pet)
{
    Attribute* item = new Attribute(items.get_attribute());
    int price = item->get_price();
    int money = pet.get_money();
    if (price > money)
    {
        delete item;
        throw std::invalid_argument("Not enough money to buy this product.");
    }
    pet.set_money(-price);
    return item;
}

size_t Shop::size() const noexcept
{
    return items.size();
}