#include <iostream>
#include "Room.h"


class Room
{
protected:
    //wall
    //flor -> jak to zrealizować graficznie??
    std::string wall;
    std::string floor;

public:
    Room() = default;
    ~Room() = default;
    virtual void use_special_method() = 0;

    friend class Pet;
};