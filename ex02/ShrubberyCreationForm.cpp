#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <stdexcept>

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target) {}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)
	: AForm(other), _target(other._target) {}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other) {
	if (this != &other)
	{
		_target = other._target;
		AForm::operator=(other);
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

void ShrubberyCreationForm::performAction() const {
	std::ofstream file((_target + "_shrubbery").c_str());
	if (!file)
		throw std::runtime_error("Could not open shrubbery file!");
	file << "       *               *\n"
		 << "      ***             ***\n"
		 << "     *****           *****\n"
		 << "    *******         *******\n"
		 << "   *********       *********\n"
		 << "  ***********     ***********\n"
		 << "      |||             |||\n"
		 << "______|||_____________|||______\n";
	file.close();
	if (!file)
		throw std::runtime_error("Could not write shrubbery file!");
}
