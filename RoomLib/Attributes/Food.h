#include <iostream>
#include "../RoomLib/Attribute.h"

class Food: public Attribute
{
private:
    int points;
public:
    Food(std::string name, int id, std::string path, int price, int points) noexcept;
    Food(const Food& f) noexcept;
    Food& operator=(const Food& f) noexcept;
    ~Food() = default;

    int get_points() const noexcept;

    bool operator == (const Food& f) const noexcept;

};