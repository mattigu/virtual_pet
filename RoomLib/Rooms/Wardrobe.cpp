#include "Wardrobe.h"

Wardrobe:: Wardrobe(std::vector<Attribute*>& inventory) : Room(inventory)
{
    name = "Wardrobe";
    shop = Shop(name);
}

void Wardrobe::use_attribute(Pet& pet)
{
    // pobierz wybrany attribute
    // usuń wybrany attribute z listy
    // usuń aktualny atrybut ze zwierzaka
    // wstaw wybrany atrybut do zwierzaka
    // dodaj poprzednio usunięty ze zwierzaka atrybut do listy atrybutówg

    Attribute* current_attribute = get_attribute_pointer();
    Attribute* old_clothes = pet.change_clothes(current_attribute);

    remove_attribute(); //removes the clothes you changed to from inventory

    if(old_clothes)
    {
        add_item(old_clothes); // adds just disequipped item to inventory
    }
}