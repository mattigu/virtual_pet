#include "Clothes.h"

Clothes::Clothes(std::string name, int id, std::string path, int price, std::string type) noexcept
    : Attribute(name, id, path, price), type(type)
{
}

Clothes::Clothes(const Clothes& c) noexcept
    : Attribute(c), type(c.get_type())
{
}

Clothes& Clothes::operator=(const Clothes& c) noexcept
{
    if (this != &c) {
        Attribute::operator=(c);
        type = c.get_type();
    }
    return *this;
}


std::string Clothes::get_type() const noexcept
{
    return type;
}

bool Clothes::operator == (const Clothes& c) const noexcept
{
    return Attribute::operator==(c) && type == c.get_type();
}