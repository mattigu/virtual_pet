#pragma once
#include "Attribute.h"
#include <vector>
#include <stdexcept>

class ListOfAttributes
{
private:
	std::vector<Attribute> vec;
	//Attribute current_attribute;
	std::vector<Attribute>::iterator iter;
	//void update_current();
public:
	//ListOfAttributes(Attribute a); //nie może być pusta lista, może stworzę atrybut empty??
	//ListOfAttributes(const Attribute& a);
	ListOfAttributes();
	ListOfAttributes(Attribute a);
	ListOfAttributes(const ListOfAttributes& other);  // Konstruktor kopiujący
    ListOfAttributes& operator=(const ListOfAttributes& other);  // Operator przypisania
	void add(Attribute a);
	void remove(); //usuwa current attribute, ponieważ zostanie on wykorzystany przez użytkownika
					//do tego ładnie nadalby się iterator vectora i metoda erease
	Attribute get_attribute(); //zwraca atrybut na który wskazuje aktualnie wskaźnik current
	void next() noexcept;
	void prev()	noexcept;

	size_t size() const noexcept; //do testów
};