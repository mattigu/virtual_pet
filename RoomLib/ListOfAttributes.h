#pragma once
#include "Attribute.h"
#include <vector>
#include <stdexcept>

class ListOfAttributes
{
private:
	std::vector<Attribute*> vec;
	Attribute* current_attribute;
	int i = 0;
	void update_current();
public:
	ListOfAttributes();
	//ListOfAttributes(Attribute a);
	ListOfAttributes(const std::vector<Attribute*>& given_vec);
	~ListOfAttributes();
	void add(Attribute* a);
	void remove(); //usuwa current attribute, ponieważ zostanie on wykorzystany przez użytkownika
					//do tego ładnie nadalby się iterator vectora i metoda erease
	Attribute* get_attribute();
	void next() noexcept;
	void prev()	noexcept;

	size_t size() const noexcept; //do testów
};