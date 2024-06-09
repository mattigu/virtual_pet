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
	int i = 0;
public:
	ListOfAttributes() = default;
	ListOfAttributes(std::vector<Attribute*>& a);
	~ListOfAttributes();
	void add(Attribute* a);
	void remove(bool del=false); //delete current attribute because it was used
	Attribute* get_pointer(); //actually returns a pointer
	void next() noexcept;
	void prev()	noexcept;

	bool full() const noexcept;
	bool empty() const noexcept;

	std::vector<Attribute*>::iterator begin();
	std::vector<Attribute*>::iterator end();

	size_t size() const noexcept; //for tests
};