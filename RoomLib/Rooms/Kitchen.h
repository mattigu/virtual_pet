#include <iostream>
#include "../RoomLib/Room.h"

class Kitchen : public Room
{
public:
    Kitchen(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;

    // Shop shop;
    // void buy_attribute(Pet& pet, std::string name);
};