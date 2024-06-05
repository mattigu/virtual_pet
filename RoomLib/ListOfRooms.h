#pragma once
#include <vector>
#include <stdexcept>
#include "Attribute.h"
#include "Room.h"

//czy  listORooms może dziedziczyć po ListOfAttributes?
//ale wtedy mam dostęp do dodawania i odejmowania itemków

class ListOfRooms
{
private:

public:
	//ListOfRooms(const Attribute& a);
	ListOfRooms();
	ListOfRooms(Attribute a);
	ListOfRooms(const ListOfRooms& other);  // Konstruktor kopiujący
    ListOfRooms& operator=(const ListOfRooms& other);  // Operator przypisania
	Room get_room(); //zwraca atrybut na który wskazuje iterator
	void next() noexcept;
	void prev()	noexcept;

	size_t size() const noexcept; //do testów
};