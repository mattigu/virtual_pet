#pragma once
#include <iostream>
#include "../RoomLib/Room.h"

class Bathroom : public Room
{
public:
    Bathroom(std::vector<Attribute*>& inventory);
    void use_attribute(Pet& pet) override;

    Shop shop;
};