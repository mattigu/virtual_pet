#pragma once
#include <iostream>
#include <string>

class Attribute
{
protected:
    std::string name;
    int price;
    int points;
public:
    Attribute();
    Attribute(std::string name, int price, int points) noexcept;
    Attribute(const Attribute& a) noexcept;
    Attribute& operator=(const Attribute& other);
    ~Attribute() = default;
    std::string get_name() const noexcept;
    int get_price() const noexcept;
    int get_points() const noexcept;
    bool operator == (const Attribute& a) const noexcept;

};