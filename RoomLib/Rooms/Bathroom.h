#include <iostream>
#include "../RoomLib/Room.h"

class Bathroom : public Room
{
public:
    Bathroom(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};