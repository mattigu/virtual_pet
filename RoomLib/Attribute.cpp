#include "Attribute.h"

Attribute::Attribute(std::string name, int id, std::string path, int price) noexcept
{
    this->name = name;
    this->id = id;
    this->path = path;
    this->price = price;
}

Attribute::Attribute(){}

Attribute::Attribute(const Attribute& a) noexcept
{
    name = a.get_name();
    id = a.get_id();
    path = a.get_path();
    price = a.get_price();
}

std::string Attribute:: get_name() const noexcept
{
    return name;
}

int Attribute:: get_id() const noexcept
{
    return id;
}

std::string Attribute:: get_path() const noexcept
{
    return path;
}

int Attribute:: get_price() const noexcept
{
    return price;
}

Attribute& Attribute::operator=(const Attribute& other)
{
        if (this != &other) {
            name = other.get_name();
            id = other.get_id();
            path = other.get_path();
            price = other.get_price();
        }
        return *this;
}

bool Attribute::operator == (const Attribute& a) const noexcept
{
    return id == a.get_id() && name == a.get_name() && path == a.get_path() && price == a.get_price();
}