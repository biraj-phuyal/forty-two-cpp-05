#include "Bureaucrat.hpp"
#include <iostream>

Bureaucrat::Bureaucrat(void) : _name("default"), _grade(150){
    std::cout << "Bureaucrat default constructor called" << std::endl;
}

Bureaucrat::Bureaucrat(std::string name, int grade) : _name(name) {
    if (grade < 1)
        throw (Bureaucrat::GradeTooHighException());
    else if (grade > 150)
        throw (Bureaucrat::GradeTooLowException());
    else
        this->_grade = grade;
}

Bureaucrat::Bureaucrat(const Bureaucrat &other) {
    *this = other;
}

Bureaucrat &Bureaucrat::operator=(const Bureaucrat &other) {
    if (this != &other)
    {
        const_cast<std::string&>(this->_name) = other.getName();
        this->_grade = other._grade;
    }
    return (*this);
}

Bureaucrat::~Bureaucrat(void) {
    std::cout << "Bureaucrat default destructer called" << std::endl;
}

const std::string &Bureaucrat::getName(void) const {
    return this->_name;
}

int Bureaucrat::getGrade(void) const {
    return this->_grade;
}

const char* Bureaucrat::GradeTooHighException::what(void) const throw () {
	return ("Grade too high!");
}

const char* Bureaucrat::GradeTooLowException::what(void) const throw () {
	return ("Grade too low!");
}

// TODO 5: incrementGrade() and decrementGrade().
// A smaller number means a higher rank. Check before changing the grade.

void Bureaucrat::decrementGrade(void) {
    if (this->_grade + 1 <= 150)
        ++this->_grade;
    else
        throw (Bureaucrat::GradeTooLowException());
}

void Bureaucrat::incrementGrade(void) {
    if (this->_grade - 1 >= 1)
        --this->_grade;
    else
        throw (Bureaucrat::GradeTooHighException());
}

std::ostream &operator<<(std::ostream &out, const Bureaucrat &bureaucrat) {
    out << bureaucrat.getName() << ", grade is: " << bureaucrat.getGrade() << std::endl;
    return out;
}