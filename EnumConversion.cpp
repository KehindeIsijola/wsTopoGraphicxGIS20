#include "EnumConversion.h"

int main() {
	for (int DAY = Monday; DAY <= Sunday; DAY++)
		std::cout << static_cast<Day> (DAY) << std::endl;
	Day day;
	std::cout << "Name a day: ";
	while (true)
	{
		std::cin >> day;
		std::cout << "day = " << day << std::endl;
	}
}
