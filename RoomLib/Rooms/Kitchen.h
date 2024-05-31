#include <iostream>
#include "../RoomLib/Room.h"

class Kitchen : public Room
{
public:
    Kitchen(const ListOfAttributes& a);
    void use_special_method(Pet& pet) override;
};