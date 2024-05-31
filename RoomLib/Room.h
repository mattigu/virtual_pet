#pragma once
#include "Pet.h"
#include "Attribute.h"
#include "ListOfAttributesIterator.h"

//czy ma sens że powtarzam metody z ListOfAttributes? next, prev, get_attr

class Room
{
protected:
    std::string name;
    ListOfAttributes attributes_in_room;
    Attribute current_attribute;
public:
    Room(const ListOfAttributes& a);
    ~Room() = default;
    virtual void use_special_method(Pet& pet) = 0;
    Attribute get_attribute(); //->metoda z listOfAttributes
    void remove_attribute();
    void next(); // przesuwa wskaźnik current attribute
    void prev(); // przesuwa wskaźnik current attribute

};

