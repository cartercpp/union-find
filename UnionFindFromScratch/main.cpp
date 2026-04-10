#include <iostream>
#include <iomanip>
#include "union_find.hpp"

int main()
{
	union_find<7> u;
	u.merge(0, 1);
	u.merge(1, 2);

	std::cout << "0 and 2 are in the same union: "
		<< std::boolalpha << u.connected(0, 2);
	std::cin.get();
}