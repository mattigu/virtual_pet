#include <iostream>
#include "../RoomLib/Room.h"

class Bedroom : public Room
{
public:
    Bedroom(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};