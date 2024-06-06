#include "Bedroom.h"

Bedroom:: Bedroom(const ListOfAttributes& a) : Room(a)
{
    name = "Bedroom";
}

void Bedroom::use_attribute(Pet& pet)
{
    //pobierz attribute
    //use attribiute - włącz lampę czy użyj opaski na oczy
    //current_attribute = get_attribute();
    pet.set_sleeping(true);

}