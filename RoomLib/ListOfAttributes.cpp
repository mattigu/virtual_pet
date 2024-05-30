#include "ListOfAttributes.h"


void ListOfAttributes::add(Attribute a)
{
    vec.push_back(a);
}


// ListOfAttributes::ListOfAttributes(Attribute a) :
//     vec({a}), iter(vec.begin()), current_attribute(a) {}
ListOfAttributes::ListOfAttributes(const Attribute& a)
{
    vec.push_back(a);
    iter = vec.begin();
    update_current();
}


Attribute ListOfAttributes::get_attribute()
{
    return current_attribute;
}

void ListOfAttributes::update_current()
{
    //if (iter != vec.end())
    {
        //current_attribute = *iter;
        current_attribute = vec[i];
    }
    // else
    // {
    //     throw std::invalid_argument("List cannot be empty");
    // }
}

void ListOfAttributes::next() noexcept
{
    if (!vec.empty())
    {
        //++iter;

        // if (iter == vec.end()) {
        //     iter = vec.begin();
        // }
        ++i;
        if (i == vec.size()-1){
            i = 0;
        }
        update_current();
    }
}


void ListOfAttributes::prev() noexcept
{
    if (iter == vec.begin()) {
        iter = vec.end();
    }
    --iter;
    update_current();
}

size_t ListOfAttributes::size() const noexcept
{
    return vec.size();
}