#pragma once
#include "Attribute.h"
#include <vector>

class ListOfAttributes
{
private:
	std::vector<Attribute> f;

public:
	ListOfAttributes() = default;
	void add(Attribute a);

};