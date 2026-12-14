#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <stdexcept>

static void check(bool condition, const std::string &message)
{
	if (!condition)
		throw std::runtime_error("Test failed: " + message);
}

static void testForm(AForm &form, int signGrade, int executeGrade)
{
	Bureaucrat chief("Chief", 1);
	Bureaucrat signer("Signer", signGrade);
	Bureaucrat executor("Executor", executeGrade);
	Bureaucrat weakSigner("Weak signer", signGrade + 1);
	Bureaucrat weakExecutor("Weak executor", executeGrade + 1);
	bool rejected = false;

	std::cout << "\n--- " << form.getName() << " ---" << std::endl;
	check(!form.getSigned(), "new form must be unsigned");
	check(form.getSignGrade() == signGrade, "signing grade");
	check(form.getExecuteGrade() == executeGrade, "execution grade");
	std::cout << form << std::endl;
	try
	{
		form.execute(chief);
	}
	catch (const AForm::NotSignedException &error)
	{
		rejected = true;
		std::cout << "Expected rejection: " << error.what() << std::endl;
	}
	check(rejected, "unsigned execution must throw");
	chief.executeForm(form);
	rejected = false;
	try
	{
		form.beSigned(weakSigner);
	}
	catch (const AForm::GradeTooLowException &)
	{
		rejected = true;
	}
	check(rejected && !form.getSigned(), "low signing grade must be rejected");
	weakSigner.signForm(form);
	signer.signForm(form);
	check(form.getSigned(), "exact signing grade must be accepted");
	rejected = false;
	try
	{
		form.execute(weakExecutor);
	}
	catch (const AForm::GradeTooLowException &)
	{
		rejected = true;
	}
	check(rejected, "low execution grade must throw");
	weakExecutor.executeForm(form);
	form.execute(executor);
	executor.executeForm(form);
	std::cout << form << std::endl;
}

static void testCreation(const Intern &intern, const std::string &name,
	const std::string &target, const std::string &expectedName,
	int signGrade, int executeGrade)
{
	AForm *form = intern.makeForm(name, target);
	check(form != NULL, "known form name must return a form");
	try
	{
		check(form->getName() == expectedName, "correct form must be created");
		testForm(*form, signGrade, executeGrade);
	}
	catch (...)
	{
		delete form;
		throw;
	}
	delete form;
}

static void testUnknownForm(const Intern &intern, const std::string &name)
{
	AForm *form = intern.makeForm(name, "unused");
	bool rejected = (form == NULL);
	delete form;
	check(rejected, "unknown form name must return NULL");
}

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	try
	{
		Intern intern;
		Intern copied(intern);
		Intern assigned;
		assigned = copied;

		testCreation(intern, "shrubbery creation", "home",
			"ShrubberyCreationForm", 145, 137);
		testCreation(copied, "robotomy request", "Bender",
			"RobotomyRequestForm", 72, 45);
		testCreation(assigned, "presidential pardon", "Arthur Dent",
			"PresidentialPardonForm", 25, 5);

		std::ifstream file("home_shrubbery");
		std::string line;
		check(file.good() && std::getline(file, line) && !line.empty(),
			"shrubbery target file must contain trees");

		std::cout << "\n--- Unknown form names ---" << std::endl;
		testUnknownForm(intern, "coffee request");
		testUnknownForm(intern, "");
		testUnknownForm(intern, "Robotomy Request");
		testUnknownForm(intern, "robotomy request ");

		std::cout << "\n--- Creation after an invalid request ---" << std::endl;
		testCreation(intern, "presidential pardon", "Ford Prefect",
			"PresidentialPardonForm", 25, 5);
		std::cout << "\nAll tests passed." << std::endl;
	}
	catch (const std::exception &error)
	{
		std::cout << error.what() << std::endl;
		return 1;
	}
	return 0;
}

