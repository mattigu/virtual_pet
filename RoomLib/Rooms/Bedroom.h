#pragma once
#include <iostream>
#include "../RoomLib/Room.h"

class Bedroom : public Room
{
    bool is_sleeping = false;
public:
    Bedroom(std::vector<Attribute*>& inventory);
    void use_attribute(Pet& pet) override;
};
