#include "ListOfAttributesIterator.h"


ListOfAttributes::ListOfAttributes()
{}

ListOfAttributes::ListOfAttributes(Attribute a)
{
    vec.reserve(10);
    vec.push_back(a);
    iter = vec.begin();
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

void ListOfAttributes::add(Attribute a)
{
    vec.push_back(a);
}

void ListOfAttributes::remove()
//usuwam obiekt na któy teraz wskazuje iterator
//TODOprzypadek gdy usunę wszystko
{
    vec.erase(iter);
    if (iter == vec.end() and !vec.empty())
    {
        iter = vec.begin();
    }
}

Attribute ListOfAttributes::get_attribute()
{
    //return current_attribute;
    if (iter != vec.end())
        return *iter;
    else
        throw std::invalid_argument("Out of range");
}


void ListOfAttributes::next() noexcept
{
    if (!vec.empty())
    {
        ++iter;
        if (iter == vec.end())
        {
            iter = vec.begin();
        }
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
    }
}

size_t ListOfAttributes::size() const noexcept
{
    return vec.size();
}