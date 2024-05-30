#include "Attribute.h"

Attribute::Attribute(std::string name, int id) noexcept
{
    this->name = name;
    this->id = id;
}

std::string Attribute:: get_name() const noexcept
{
    return name;
}

int Attribute:: get_id() const noexcept
{
    return id;
}

bool Attribute::operator == (const Attribute& a) const noexcept
{
    return id == a.get_id();
}