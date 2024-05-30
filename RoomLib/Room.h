#include "Room.h"
#include "Pet.h"
#include "Attribute.h"
#include "ListOfAttributes.h"

class Room
{
protected:
    std::string name;
    ListOfAttributes attributes;
    Attribute* current_attribute
public:
    Room() = default;
    //~Room() = default;
    virtual void use_special_method() = 0;
    Attribute get_attribute(); //->metoda z listOfAttributes
    void next(); // przesuwa wskaźnik current attribute
    void prev(); // przesuwa wskaźnik current attribute

};

