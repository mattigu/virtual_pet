#pragma once
#include <iostream>
#include <string>

class Attribute
{
protected:
    std::string name;
    int id;
public:
    Attribute();
    Attribute(std::string name, int id) noexcept;
    Attribute(const Attribute& a) noexcept;
    Attribute& operator=(const Attribute& other);
    ~Attribute() = default;
    std::string get_name() const noexcept;
    int get_id() const noexcept;

    bool operator == (const Attribute& a) const noexcept;


};