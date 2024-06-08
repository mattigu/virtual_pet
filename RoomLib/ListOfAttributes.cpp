#include "ListOfAttributes.h"

/*
zaimplementowany głupi 'iterator' !!!
chciałabym to zrobić z iteratorem, ale mam błąd przy zwracaniu atrybutu przy dereferencji
patrz: ListOfAttributesIterator.cpp
*/

void ListOfAttributes::add(Attribute* a)
{
    vec.push_back(a);
    // i = vec.size() - 1; this would be useful, tests don't pass but pretty sure it works
    if (vec.size() == 1)
        i = 0;
}

void ListOfAttributes::remove(bool del)
{

    if(del == true)
    {
        delete vec.at(i);
    }

    vec.erase(vec.begin() + i);
    if (i==(vec.size()))
    {
        prev();
    }
}

ListOfAttributes::ListOfAttributes(std::vector<Attribute*>& a)
{
    vec = a;
}

ListOfAttributes::~ListOfAttributes()
{
    for (auto i : vec)
    {
        delete i;
    }
    vec.clear();
}

Attribute ListOfAttributes::get_attribute()
{ // this needs to be deleted, but i can't bother to swap it everywhere right now
    return *vec.at(i);
}

Attribute* ListOfAttributes::get_pointer()
{
    if (vec.empty() == true)
    {
        return nullptr;
    }
    return vec.at(i);
}

void ListOfAttributes::next() noexcept
{
    if(++i==vec.size())
    {
        i = 0;
    }
}

void ListOfAttributes::prev() noexcept
{
    if(i-- == 0)
    {
        i = std::max(vec.size() - 1, 0LU); // for the case that vector is empty
    }
}

bool ListOfAttributes::full() const noexcept
{
    return vec.size() == MAX_SIZE;
}

bool ListOfAttributes::empty() const noexcept
{
    return vec.empty();
}

std::vector<Attribute*>::iterator ListOfAttributes::begin()
{
    return vec.begin();
}

std::vector<Attribute*>::iterator ListOfAttributes::end()
{
    return vec.end();
}

size_t ListOfAttributes::size() const noexcept
{
    return vec.size();
}