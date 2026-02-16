#include <string_view>
#include "Employee.h"
#include "FixedPointDecimal.h"
#include "Helpers.h"
// RomanNumerals.cpp : Defines the entry point for the application.
//

static constexpr FpInt64_2 f = FpInt64_2(100000.54454656);


bool VerifyName(std::string_view name) {
	if (name.length() == 0 || name.length() > 30) {
		return false;
	}
	for (char c : name) {
		if (!std::isalpha(c) && c != '-' && c != ' ') {
			return false;
		}
	}
	return true;
}

bool VerifyDepartment(Department dept) {
	switch (dept) {
	case Department::HR:
	case Department::Finance:
	case Department::IT:
	case Department::Sales:
	case Department::GeneralServices:
		return true;
	default:
		return false;
	}
}

bool VerifyEducationalLevel(EducationLevel level) {
	switch (level) {
	case EducationLevel::None:
	case EducationLevel::Primary:
	case EducationLevel::Secondary:
	case EducationLevel::Tertiary:
		return true;
	default:
		return false;
	}
}

bool VerifyDOB(std::chrono::sys_days dateOfBirth) {
	auto today = TodaySysDays();
	if (today < dateOfBirth) {
		return false;
	}
	else if (today - dateOfBirth > std::chrono::years{18}) {
		return true;
	}
	else {
		return false;
	}
}

bool VerifyDateOfEmployment(std::chrono::sys_days dateOfEmployment) {
	auto today = TodaySysDays();

	if (today > dateOfEmployment) {
		return false;
	}
	return true;

}

Employee::Employee(const CPRNumber& cprNumber, std::string_view firstName, std::string_view lastName, const Department department, const Currency baseSalary, const EducationLevel educationLevel, std::chrono::year_month_day dateOfBirth, std::chrono::year_month_day dateOfEmployment, std::string_view country) {
	SetCprNumber(cprNumber);
	SetFirstName(firstName);
	SetLastName(lastName);
	SetDepartment(department);
	SetBaseSalary(baseSalary);
	SetEducationLevel(educationLevel);
	SetDateOfBirth(dateOfBirth);
	SetDateOfEmployment(dateOfEmployment);
	SetCountry(country);
}

std::string_view Employee::GetCprNumber() {
	return std::string_view(_cprNumber.data(), 10);
}
void Employee::SetCprNumber(const CPRNumber& cpr) {
	for (char c : cpr) {
		if (!std::isdigit(c)) {
			throw std::invalid_argument{"The CPR number must be 10 numeric characters: " + std::string(cpr.data(), cpr.size()) };
		}
	}
	_cprNumber = cpr;
}

std::string_view Employee::GetFirstName() {
	return std::string_view(_firstName);
}
void Employee::SetFirstName(std::string_view firstName) {
	bool valid = VerifyName(firstName);
	if (!valid) {
		throw std::invalid_argument{"First name must be between 1 and 30 characters"};
	}
	_firstName = firstName;
}

std::string_view Employee::GetLastName() {
	return std::string_view(_lastName);
}
void Employee::SetLastName(std::string_view lastName) {
	bool valid = VerifyName(lastName);
	if (!valid) {
		throw std::invalid_argument{ "Last name must be between 1 and 30 characters" };
	}
	_lastName = lastName;
}

Department Employee::GetDepartment() {
	return _department;
}
void Employee::SetDepartment(Department department) {
	bool valid = VerifyDepartment(department);
	if (!valid) {
		throw std::invalid_argument{"Department ID " + std::to_string(uint8_t(department)) + " is not valid"};
	}
	_department = department;
}

Currency Employee::GetBaseSalary() {
	return _baseSalary;
}
void Employee::SetBaseSalary(Currency salary) {
	if (salary < Currency{ 20000.0 } || salary > Currency{ 100000.0 }) {
		throw std::invalid_argument{ "Base salary is invalid. The salary must be min 20000, and max 100000" };
	}
	_baseSalary = salary;
}

std::chrono::sys_days Employee::GetDateOfBirth() {
	return _dateOfBirth;
}
void Employee::SetDateOfBirth(std::chrono::sys_days dateOfBirth) {
	bool valid = VerifyDateOfEmployment(dateOfBirth);
	if (!valid) {
		throw std::invalid_argument{ "Date of birth is invalid. The person must be equal to or greater than 18 years old" };
	}
	_dateOfBirth = dateOfBirth;
}

std::chrono::sys_days Employee::GetDateOfEmployment() {
	return _dateOfEmployment;
}
void Employee::SetDateOfEmployment(std::chrono::sys_days dateOfEmployment) {
	bool valid = VerifyDateOfEmployment(dateOfEmployment);
	if (!valid) {
		throw std::invalid_argument{"Date of employment is invalid. It must be equal to or lower than the present day"};
	}
	_dateOfEmployment = dateOfEmployment;
}

std::string_view Employee::GetCountry() {
	return std::string_view(_country);
}
void Employee::SetCountry(std::string_view country) {
	_country = country;
}

EducationLevel Employee::GetEducationLevel() {
	return _educationLevel;
}
void Employee::SetEducationLevel(EducationLevel eduLevel) {
	bool valid = VerifyEducationalLevel(eduLevel);
	if (!valid) {
		throw std::invalid_argument{ "Education ID " + std::to_string(uint8_t(eduLevel)) + " is not valid" };
	}
	_educationLevel = eduLevel;
}

Currency Employee::GetSalary() {
	return _baseSalary + (static_cast<uint8_t>(_educationLevel) * 1220);
}
FpInt64_2 Employee::GetDiscount() {
	auto today = TodaySysDays();
	auto daysOfEmployment = today - _dateOfEmployment;
	auto yearsOfEmployment = std::chrono::duration_cast<std::chrono::years>(daysOfEmployment);
	return  FpInt64_2{ 0.5 } * yearsOfEmployment.count();
}

FpInt64_2 Employee::getShippingCosts() {
	if (_country == "Denmark" || _country == "Sweden" || _country == "Norway") {
		return FpInt64_2{0.0};
	}
	else if(_country == "Finland" || _country == "Iceland") {
		return FpInt64_2{0.5 };

	}
}

