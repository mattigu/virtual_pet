#pragma once
#include "Attribute.h"
#include <vector>

class ListOfAttributes
{
private:
	std::vector<Attribute> vec;
	Attribute* current_attribute;

public:
	ListOfAttributes();
	void add(Attribute a);
	Attribute get_attribute(); //zwraca atrybut na który wskazuje aktualnie wskaźnik current
	void next() noexcept;
	void prev()	noexcept;
};