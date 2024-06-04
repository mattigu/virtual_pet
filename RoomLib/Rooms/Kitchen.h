#include <iostream>
#include "../RoomLib/Room.h"

class Kitchen : public Room
{
    //dodać jeszcze jakiś path do obrazu?
    // dodać wywołanie sklepu
public:
    Kitchen(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};