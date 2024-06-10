#pragma once
#include <iostream>
#include <map>
#include <string>
#include "ListOfAttributes.h"
#include "Attribute.h"
#include "Pet.h"


class Shop
{
private:
    std::map<std::string, Attribute> itemList;
    std::map<std::string, Attribute>::iterator it;

public:
    Shop() = default;
    Shop(std::string room_name);
    ~Shop() = default;
    // Shop(const Shop& other);
    // Shop& operator=(const Shop& other);

    std::map<std::string, Attribute>::iterator begin();
    std::map<std::string, Attribute>::iterator end();

    Attribute* get_item(std::string name);
    Attribute* buy_item(Pet& pet, std::string name);
    int size() const noexcept; // for tests
};