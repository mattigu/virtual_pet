#include <iostream>
#include "../RoomLib/Room.h"

class Bedroom : public Room
{
    //dodać jeszcze jakiś path do obrazu?
    // dodać wywołanie sklepu
public:
    Bedroom(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};