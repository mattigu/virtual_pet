#include <iostream>
#include "../RoomLib/Room.h"

class Bathroom : public Room
{
    //dodać jeszcze jakiś path do obrazu?
    // dodać wywołanie sklepu
public:
    Bathroom(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};