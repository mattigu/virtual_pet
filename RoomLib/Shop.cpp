#include "Shop.h"
#include "../RoomLib/Rooms/Kitchen.h"

Shop::Shop(Room& room)
{
    if (Kitchen* kitchen = dynamic_cast <Kitchen*> (&room))
    {
        items[APPLE] = Attribute("apple", 15, 10);
        items[BANANA] = Attribute("banana", 20, 15);
        items[PIZZA] = Attribute("pizza", 30, 30);
        items[ICE_CREAM] = Attribute("ice cream", 25, 10);
        items[DONUT] = Attribute("donut", 20, 25);
        items[BURGER] = Attribute("burger", 35, 35);
        items[MILKSHAKE] = Attribute("milkshake", 10, 10);
        items[CAKE] = Attribute("cake", 25, 20);
        current_item = APPLE;
        this->room = "Kitchen";
    }

}

Attribute* Shop::get_item() noexcept 
{
   Attribute item = items[current_item];
   return new Attribute(item.get_name(), item.get_price(), item.get_points());
}


void Shop::next_item() noexcept
{
    current_item = static_cast<FoodEnum>((current_item + 1) % ITEM_COUNT);
}

void Shop::previous_item() noexcept
{
    current_item = static_cast<FoodEnum>((current_item + ITEM_COUNT - 1) % ITEM_COUNT);
}

Attribute* Shop::buy_item(Pet& pet)
{
    Attribute item = items[current_item];
    int price = item.get_price();
    int money = pet.get_money();
    if (price > money) {
        throw std::invalid_argument("Not enough money to buy this product.");
    }
    pet.set_money(-price);
    return new Attribute(item.get_name(), item.get_price(), item.get_points());
}

int Shop::size() const noexcept
{
    return ITEM_COUNT;
}