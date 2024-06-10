#pragma once
#include <iostream>
#include "../RoomLib/Room.h"

class Bedroom : public Room
{
    bool is_sleeping = false;
    //jeśli śpi to zablokować możliwość zmiany pokoju?
public:
    Bedroom(std::vector<Attribute*>& inventory);
    void use_attribute(Pet& pet) override;
    // void set_sleeping();
};
