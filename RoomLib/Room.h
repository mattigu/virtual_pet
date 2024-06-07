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
    Room(std::vector<Attribute*>& inventory);
    ~Room() = default;
    virtual void use_attribute(Pet& pet) = 0;
    Attribute get_attribute(); //->metoda z listOfAttributes
    Attribute* get_attribute_pointer();
    void remove_attribute(bool del=false);
    void next(); // przesuwa wskaźnik current attribute
    void prev(); // przesuwa wskaźnik current attribute
    void add_item(Attribute* item);
    // void buy_item();

    Shop shop;
    void buy_attribute(Pet& pet, std::string name);

};

