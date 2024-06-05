#include "Soap.h"

Soap::Soap(std::string name, int id, std::string path, int price, int points) noexcept
    : Attribute(name, id, path, price), points(points)
{
}

Soap::Soap(const Soap& f) noexcept
    : Attribute(f), points(f.get_points())
{
}

Soap& Soap::operator=(const Soap& f) noexcept
{
    if (this != &f) {
        Attribute::operator=(f);
        points = f.get_points();
    }
    return *this;
}


int Soap::get_points() const noexcept
{
    return points;
}

bool Soap::operator == (const Soap& f) const noexcept
{
    return Attribute::operator==(f) && points == f.get_points();
}