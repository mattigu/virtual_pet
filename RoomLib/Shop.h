#pragma once
#include <iostream>
#include "ListOfAttributesIterator.h"
#include "Attribute.h"
#include "Pet.h"
#include "Room.h"

enum FoodEnum {
    APPLE,
    BANANA,
    PIZZA,
    ICE_CREAM,
    DONUT,
    BURGER,
    MILKSHAKE,
    CAKE,
    ITEM_COUNT
};

class Shop
{
private:
    Attribute items[ITEM_COUNT];
    FoodEnum current_item;
    std::string room;

public:
    Shop(Room& room);
    ~Shop() = default;

    Attribute* get_item() noexcept;

    void next_item() noexcept;
    void previous_item() noexcept;

    Attribute* buy_item(Pet& pet);

    int size() const noexcept; // for tests
};