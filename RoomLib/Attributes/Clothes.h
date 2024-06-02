#include <iostream>
#include "../RoomLib/Attribute.h"

class Clothes: public Attribute
{
private:
    std::string type;
public:
    Clothes(std::string name, int id, std::string path, int price, std::string) noexcept;
    Clothes(const Clothes& c) noexcept;
    Clothes& operator=(const Clothes& c) noexcept;
    ~Clothes() = default;

    std::string get_type() const noexcept;

    bool operator == (const Clothes& c) const noexcept;

};