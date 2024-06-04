#pragma once
#include <iostream>
#include "ListOfAttributesIterator.h"
#include "Attribute.h"
#include "Pet.h"
#include "Room.h"

class Shop
{
private:
    ListOfAttributes items;
public:
    Shop(Room& room);
    Shop(); // for tests
    ~Shop() = default;

    Attribute* get_item() noexcept;

    void next_item() noexcept;
    void previous_item() noexcept;

    Attribute* buy_item(Pet& pet);

    size_t size() const noexcept; // for tests
};