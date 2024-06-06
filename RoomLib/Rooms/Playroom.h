#include <iostream>
#include "../RoomLib/Room.h"

class Playroom : public Room
{
    //dodać jeszcze jakiś path do obrazu?
public:
    Playroom(const ListOfAttributes& a);
    void use_attribute(Pet& pet) override;
    //void play_minigame(Minigame& minigame);
};