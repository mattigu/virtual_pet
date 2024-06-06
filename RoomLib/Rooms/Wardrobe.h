#include <iostream>
#include "../RoomLib/Room.h"

class Wardrobe : public Room
{
public:
    Wardrobe(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};