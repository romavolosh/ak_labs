#include <iostream>

#include "calculator.h"

int main()
{
	Calculator calc;

	std::cout << "Add(2, 3) = " << calc.Add(2, 3) << "\n";
	std::cout << "Sub(7, 4) = " << calc.Sub(7, 4) << "\n";
	return 0;
}
