#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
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

static void testCopies()
{
	Bureaucrat chief("Chief", 1);
	ShrubberyCreationForm original("copied_garden");
	original.beSigned(chief);
	ShrubberyCreationForm copied(original);
	ShrubberyCreationForm assigned;
	assigned = original;
	check(copied.getSigned() && assigned.getSigned(), "shrubbery copies preserve signature");
	assigned.execute(chief);
	std::ifstream file("copied_garden_shrubbery");
	check(file.good(), "shrubbery assignment preserves target");

	RobotomyRequestForm robot("Copied robot");
	robot.beSigned(chief);
	RobotomyRequestForm robotCopy(robot);
	RobotomyRequestForm robotAssigned;
	robotAssigned = robotCopy;
	check(robotAssigned.getSigned(), "robotomy copies preserve signature");
	robotAssigned.execute(chief);

	PresidentialPardonForm pardon("Copied prisoner");
	pardon.beSigned(chief);
	PresidentialPardonForm pardonCopy(pardon);
	PresidentialPardonForm pardonAssigned;
	pardonAssigned = pardonCopy;
	check(pardonAssigned.getSigned(), "pardon copies preserve signature");
	pardonAssigned.execute(chief);

	AForm *polymorphic = new PresidentialPardonForm("Arthur Dent");
	chief.signForm(*polymorphic);
	chief.executeForm(*polymorphic);
	delete polymorphic;
}

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	try
	{
		ShrubberyCreationForm shrubbery("home");
		RobotomyRequestForm robotomy("Bender");
		PresidentialPardonForm pardon("Ford Prefect");

		testForm(shrubbery, 145, 137);
		testForm(robotomy, 72, 45);
		testForm(pardon, 25, 5);
		std::ifstream file("home_shrubbery");
		std::string line;
		check(file.good() && std::getline(file, line) && !line.empty(),
			"shrubbery file must contain trees");

		std::cout << "\n--- Repeated robotomy attempts ---" << std::endl;
		Bureaucrat chief("Chief", 1);
		// home_shrubbery is a file, so a path inside it cannot be opened.
		ShrubberyCreationForm badPath("home_shrubbery/tree");
		badPath.beSigned(chief);
		bool rejected = false;
		try
		{
			badPath.execute(chief);
		}
		catch (const std::runtime_error &error)
		{
			rejected = true;
			std::cout << "Expected file error: " << error.what() << std::endl;
		}
		check(rejected, "file opening failure must throw");
		for (int i = 0; i < 10; ++i)
			chief.executeForm(robotomy);
		std::cout << "\n--- Copying and polymorphism ---" << std::endl;
		testCopies();
		std::cout << "\nAll tests passed." << std::endl;
	}
	catch (const std::exception &error)
	{
		std::cout << error.what() << std::endl;
		return 1;
	}
	return 0;
}
