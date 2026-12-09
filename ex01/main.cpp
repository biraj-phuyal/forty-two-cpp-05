#include "Bureaucrat.hpp"
#include <iostream>

int main()
{
	try
	{
		Bureaucrat alice("Alice", 42);
		std::cout << alice << std::endl;
		alice.incrementGrade();
		std::cout << alice << std::endl;
		alice.decrementGrade();
		std::cout << alice << std::endl;
	}
	catch (const std::exception &error)
	{
		std::cout << error.what() << std::endl;
	}

	const int grades[] = {0, 151, 1, 150};
	for (int i = 0; i < 4; ++i)
	{
		std::cout << "Testing grade " << grades[i] << std::endl;
		try
		{
			Bureaucrat bob("Bob", grades[i]);
			if (grades[i] == 1)
				bob.incrementGrade();
			else
				bob.decrementGrade();
		}
		catch (const std::exception &error)
		{
			std::cout << error.what() << std::endl;
		}
	}
	return 0;
}
