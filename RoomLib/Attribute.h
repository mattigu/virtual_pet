#pragma once
#include <iostream>
#include <string>

class Attribute
{
protected:
    std::string name;
    int id;
public:
    Attribute(std::string name, int id) noexcept;
    Attribute() = default;
    Attribute(const Attribute& a) noexcept;
    ~Attribute() = default;
    std::string get_name() const noexcept;
    int get_id() const noexcept;

    bool operator == (const Attribute& a) const noexcept;

    //Attribute& operator=(const Attribute& other);
};