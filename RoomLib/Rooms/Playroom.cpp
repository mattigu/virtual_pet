#include "Playroom.h"

Playroom:: Playroom(const ListOfAttributes& a) : Room(a)
{
    name = "Playroom";
}

void Playroom::use_attribute(Pet& pet)
{
    //pobierz attribute - wybraną grę
    // ustaw wskaźnik zwierzaka
    // uruchom grę
    current_attribute = get_attribute();
    pet.set_bored(current_attribute.get_id());
    //uruchom grę
}