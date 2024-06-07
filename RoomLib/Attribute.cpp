#include "Attribute.h"

Attribute::Attribute(std::string name, int price, int points) noexcept
{
    this->name = name;
    this->price = price;
    this->points = points;
}

Attribute::Attribute()
    : name("None") {}

Attribute::~Attribute(){}

Attribute::Attribute(const Attribute& a) noexcept
{
    name = a.get_name();
    price = a.get_price();
    points = a.get_points();
}

std::string Attribute:: get_name() const noexcept
{
    return name;
}

int Attribute:: get_price() const noexcept
{
    return price;
}

int Attribute:: get_points() const noexcept
{
    return points;
}

Attribute& Attribute::operator=(const Attribute& other)
{
        if (this != &other) {
            name = other.get_name();
            price = other.get_price();
            points = other.get_points();
        }
        return *this;
}

bool Attribute::operator == (const Attribute& a) const noexcept
{
    return name == a.get_name() && price == a.get_price() && points == a.get_points();
}