#include <iostream>
#include "Room.h"
#include "Pet.h"
#include <vector>
#include "Attribute.h"

class Room
{
protected:
    //wall
    //flor -> jak to zrealizować graficznie??
    std::string wall;
    std::string floor;

    // struct Atribute
    // {
    //     std::string name;
    //     int points;
    // };

    std::vector<Attribute> attributes;
public:
    Room() = default;
    ~Room() = default;
    virtual void use_special_method() = 0;
    Attribute get_attribute();
    // void next_attribute();
    // void previous_attribute();
    // void buy_attribute();

    friend class Pet;
};

