#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

int main()
{
	try
	{
		Bureaucrat alice("Alice", 42);
		Bureaucrat bob("Bob", 100);
		Form form("Leave request", 42, 21);

		std::cout << form << std::endl;
		bob.signForm(form);
		alice.signForm(form);
		std::cout << form << std::endl;
	}
	catch (const std::exception &error)
	{
		std::cout << error.what() << std::endl;
		return 1;
	}

	try
	{
		Form invalid("Invalid", 0, 150);
	}
	catch (const std::exception &error)
	{
		std::cout << error.what() << std::endl;
	}
	return 0;
}
