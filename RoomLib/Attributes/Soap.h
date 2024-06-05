#include <iostream>
#include "../RoomLib/Attribute.h"

//do łazienki - różne mydła, różna moc czyszczenia

//odworowanie Food
// jak to zmienić??

class Soap: public Attribute
{
private:
    int points;
public:
    Soap(std::string name, int id, std::string path, int price, int points) noexcept;
    Soap(const Soap& f) noexcept;
    Soap& operator=(const Soap& f) noexcept;
    ~Soap() = default;

    int get_points() const noexcept;

    bool operator == (const Soap& f) const noexcept;

};