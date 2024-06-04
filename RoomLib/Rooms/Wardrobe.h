#include <iostream>
#include "../RoomLib/Room.h"

class Wardrobe : public Room
{
    //dodać jeszcze jakiś path do obrazu?
    // dodać wywołanie sklepu
public:
    Wardrobe(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
};