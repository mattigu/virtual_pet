#pragma once
#include <iostream>
#include <string>

class Attribute
{
protected:
    std::string name;
    int id;
    std::string path;
    int price;
public:
    Attribute();
    Attribute(std::string name, int id, std::string path, int price) noexcept;
    Attribute(const Attribute& a) noexcept;
    Attribute& operator=(const Attribute& other);
   // ~Attribute() = default;
    virtual ~Attribute() = default;
    std::string get_name() const noexcept;
    int get_id() const noexcept;
    std::string get_path() const noexcept;
    int get_price() const noexcept;

    bool operator == (const Attribute& a) const noexcept;

};