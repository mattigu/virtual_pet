#pragma once
#include <iostream>
#include <map>
#include <string>
#include "ListOfAttributesIterator.h"
#include "Attribute.h"
#include "Pet.h"
#include "Room.h"


class Shop
{
private:
    std::map<std::string, Attribute> itemList;
    std::string room;
    std::map<std::string, Attribute>::iterator it;

public:
    Shop(Room& room);
    ~Shop() = default;

    Attribute* get_item(std::string name);

    Attribute* buy_item(Pet& pet, std::string name);

    int size() const noexcept; // for tests
};