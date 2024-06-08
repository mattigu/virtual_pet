#pragma once
#include "Attribute.h"
#include <vector>
#include <algorithm>
#include <stdexcept>

class ListOfAttributes
{
private:
	const int MAX_SIZE = 20 ;
	std::vector<Attribute*> vec;
	//std::vector<Attribute>::iterator iter;
	int i = 0; //głupi iterator
public:
	ListOfAttributes() = default; //czy zawsze jest potrzebny default constructor??
	ListOfAttributes(std::vector<Attribute*>& a); //nie może być pusta lista, może stworzę atrybut empty??
	~ListOfAttributes();
	//ListOfAttributes(const Attribute& a);
	void add(Attribute* a);
	void remove(bool del=false); //usuwa current attribute, ponieważ zostanie on wykorzystany przez użytkownika
					//do tego ładnie nadalby się iterator vectora i metoda erease
	Attribute get_attribute(); //zwraca atrybut na który wskazuje aktualnie wskaźnik current
	Attribute* get_pointer(); //actually returns a pointer
	void next() noexcept;
	void prev()	noexcept;

	bool full() const noexcept;
	bool empty() const noexcept;

	std::vector<Attribute*>::iterator begin();
	std::vector<Attribute*>::iterator end();

	size_t size() const noexcept; //do testów
};