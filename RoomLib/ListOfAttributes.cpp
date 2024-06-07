#include "ListOfAttributes.h"


void ListOfAttributes::add(Attribute* a)
{
    vec.push_back(a);
}

void ListOfAttributes::remove(bool del)
{

    if(del == true)
    {
        delete vec.at(i);
    }

    vec.erase(vec.begin() + i);


    if (i == 0)
        update_current();
    else
        prev();
}

ListOfAttributes::ListOfAttributes(std::vector<Attribute*> a)
{
    // vec.reserve(3);
    vec = a;
    update_current();
}

ListOfAttributes::~ListOfAttributes()
{
    for (auto i : vec)
    {
        delete i;
    }
    vec.clear();
}


ListOfAttributes::~ListOfAttributes()
{
    for (auto i : vec)
    {
        delete i;
    }
    vec.clear();
}

// ListOfAttributes::ListOfAttributes(Attribute a)
// {
//     vec.push_back(a);
//     update_current();
// }


Attribute* ListOfAttributes::get_attribute()
{
    update_current();
    return current_attribute;
}

Attribute* ListOfAttributes::get_pointer()
{
    update_current();
    return vec.at(i);
}

void ListOfAttributes::update_current()
{
    current_attribute = *vec[i];
}

void ListOfAttributes::next() noexcept
{
    if (i == vec.size()-1){
        i = 0;
    }
    else
    {
        ++i;
    }
    update_current();

}


void ListOfAttributes::prev() noexcept
{
    if (i == 0)
    {
        i = vec.size() - 1;
    }
    else
    {
        --i;
    }
    update_current();
}

size_t ListOfAttributes::size() const noexcept
{
    return vec.size();
}