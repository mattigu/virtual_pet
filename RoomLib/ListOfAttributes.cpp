#include "ListOfAttributes.h"



void ListOfAttributes::add(Attribute a)
{
    vec.push_back(a);
    if (vec.size() == 1)
    {
        current_attribute = &vec[0];
    }
}

ListOfAttributes::ListOfAttributes()
{
    current_attribute = nullptr;
}

Attribute ListOfAttributes::get_attribute()
{
    return *current_attribute;
}

// void ListOfAttributes::next() noexcept
// {
//     current_attribute = &vec[1];
// }

// void ListOfAttributes::prev() noexcept{

// }