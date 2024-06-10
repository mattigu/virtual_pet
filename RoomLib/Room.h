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

    std::string get_name();
    virtual void use_attribute(Pet& pet) = 0;
    Attribute get_attribute(); //->metoda z listOfAttributes
    Attribute* get_attribute_pointer();
    void remove_attribute(bool del=false);
    void next(); // przesuwa wskaźnik current attribute
    void prev(); // przesuwa wskaźnik current attribute
    void add_item(Attribute* item);

    std::vector<Attribute*>::iterator items_begin_it();
    std::vector<Attribute*>::iterator items_end_it();

    std::map<std::string, Attribute>::iterator shop_begin_it();
    std::map<std::string, Attribute>::iterator shop_end_it();

    Shop shop;
    void buy_attribute(Pet& pet, std::string name);

};

