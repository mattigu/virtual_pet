#include "Kitchen.h"

Kitchen:: Kitchen(const ListOfAttributes& a) : Room(a)
{
    name = "Kitchen";
}

void Kitchen::use_special_method()
{
    int a = 10;
}