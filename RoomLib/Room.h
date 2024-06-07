#pragma once
#include "Pet.h"
#include "Attribute.h"
#include "ListOfAttributes.h"
#include "Shop.h"


class Room
{
protected:
    std::string name;
    ListOfAttributes attributes_in_room; //list of pointers
    //Attribute* current_attribute;
public:
    Room(const ListOfAttributes& a);
    ~Room() = default; //to co jest w list_of_attributes nie usuwam poza nią
    virtual void use_attribute(Pet& pet) = 0;
    Attribute* get_attribute();
    void remove_attribute();
    void next(); // przesuwa wskaźnik current attribute
    void prev(); // przesuwa wskaźnik current attribute

    Shop shop;
    void buy_attribute(Pet& pet, std::string name);

};

