#include "Food.h"

Food::Food(std::string name, int id, std::string path, int price, int points) noexcept
    : Attribute(name, id, path, price), points(points)
{
}

Food::Food(const Food& f) noexcept
    : Attribute(f), points(f.get_points())
{
}

Food& Food::operator=(const Food& f) noexcept
{
    if (this != &f) {
        Attribute::operator=(f);
        points = f.get_points();
    }
    return *this;
}


int Food::get_points() const noexcept
{
    return points;
}

bool Food::operator == (const Food& f) const noexcept
{
    return Attribute::operator==(f) && points == f.get_points();
}