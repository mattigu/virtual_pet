#include "Attribute.h"

Attribute::Attribute(std::string name, int id) noexcept
{
    this->name = name;
    this->id = id;
}

Attribute::Attribute(){}

Attribute::Attribute(const Attribute& a) noexcept
{
    name = a.get_name();
    id = a.get_id();
}

std::string Attribute:: get_name() const noexcept
{
    return name;
}

int Attribute:: get_id() const noexcept
{
    return id;
}

Attribute& Attribute::operator=(const Attribute& other)
{
        if (this != &other) {
            name = other.get_name();
            id = other.get_id();
        }
        return *this;
}

bool Attribute::operator == (const Attribute& a) const noexcept
{
    return id == a.get_id() && name == a.get_name();
}