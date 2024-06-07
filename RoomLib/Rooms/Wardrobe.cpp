#include "Wardrobe.h"

Wardrobe:: Wardrobe(const ListOfAttributes& a) : Room(a)
{
    name = "Wardrobe";
    shop = Shop(name);
}

void Wardrobe::use_attribute(Pet& pet)
{
    //pobierz wybrany attribute
    //usuń wybrany attribute z listy
    // usuń aktualny atrybut ze zwierzaka
    // wstaw wybrany atrybut do zwierzaka
    // dodaj poprzednio usunięty ze zwierzaka atrybut do listy atrybutów
    Attribute* current_attribute = get_attribute();
    Attribute* old_clothes = pet.change_clothes(current_attribute);
    if (old_clothes)
        attributes_in_room.add(old_clothes);

}