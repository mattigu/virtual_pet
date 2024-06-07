#pragma once
#include <iostream>
#include "../RoomLib/Room.h"

class Wardrobe : public Room
{
public:
    Wardrobe(std::vector<Attribute*>& inventory);
    void use_attribute(Pet& pet) override;
};