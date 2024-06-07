#pragma once
#include <iostream>
#include "../RoomLib/Room.h"

class Kitchen : public Room
{
public:
    Kitchen(std::vector<Attribute*>& inventory);
    void use_attribute(Pet& pet) override;

    Shop shop;
};