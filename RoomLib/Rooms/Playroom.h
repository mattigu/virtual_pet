#include <iostream>
#include "../RoomLib/Room.h"

class Playroom : public Room
{private:
    bool play_minigame = false;
    std::string current_game;
public:
    Playroom(std::vector<Attribute*>& inventory);
    void use_attribute(Pet& pet) override;


    bool get_status(); //czy w grze czy nie
    void set_status();
    std::string get_minigame();
};