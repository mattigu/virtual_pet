#include "ListOfAttributesIterator.h"


void ListOfAttributes::add(Attribute a)
{
    vec.push_back(a);
}

ListOfAttributes::ListOfAttributes()
{}

ListOfAttributes::ListOfAttributes(Attribute a)
{
    vec.reserve(10);
    vec.push_back(a);
    iter = vec.begin();
    //update_current();
}


ListOfAttributes::ListOfAttributes(const ListOfAttributes& other)
    : vec(other.vec), iter(vec.begin()) {}

ListOfAttributes& ListOfAttributes::operator=(const ListOfAttributes& other) {
    if (this != &other) {
        vec = other.vec;
        iter = vec.begin();
    }
    return *this;
}

Attribute ListOfAttributes::get_attribute()
{
    //return current_attribute;
    if (iter != vec.end())
        return *iter;
    else
        throw std::invalid_argument("Out of range");
}


// void ListOfAttributes::update_current()
// {
//     if (iter != vec.end())
//     {
//         current_attribute = *iter;
//     }
//     // else
//     // {
//     //     throw std::invalid_argument("List cannot be empty");
//     // }
// }

void ListOfAttributes::next() noexcept
{
    if (!vec.empty())
    {
        ++iter;
        if (iter == vec.end())
        {
            iter = vec.begin();
        }
        //update_current();
    }
}


void ListOfAttributes::prev() noexcept
{
    if (!vec.empty())
    {
        if (iter == vec.begin()) {
            iter = vec.end();
        }
        --iter;
        //update_current();
    }
}

size_t ListOfAttributes::size() const noexcept
{
    return vec.size();
}