
#pragma once
#include <string>
#include <string_view>
#include "Department.h"
#include "FixedPointDecimal.h"
#include "EducationLevel.h"
#include <chrono>
#include <array>

using CPRNumber = std::array<char, 10>;
using Discount = FixedPointDecimal<int64_t, 2>;

class Employee {
private:
	CPRNumber _cprNumber;
	std::string _firstName;
	std::string _lastName;
	Department _department;
	Currency _baseSalary;
	EducationLevel _educationLevel;
	std::chrono::sys_days _dateOfBirth;
	std::chrono::sys_days _dateOfEmployment;
	std::string _country;
	

public:
	Employee() { };
	Employee(const CPRNumber& cprNumber, std::string_view firstName, std::string_view lastName, const Department department, const Currency baseSalary, const EducationLevel educationLevel, std::chrono::year_month_day dateOfBirth, std::chrono::year_month_day dateOfEmployment, std::string_view country);
	std::string_view GetCprNumber();
	void SetCprNumber(const CPRNumber& cpr);

	std::string_view GetFirstName();
	void SetFirstName(std::string_view lastName);

	std::string_view GetLastName();
	void SetLastName(std::string_view lastName);

	Department GetDepartment();
	void SetDepartment(Department department);

	Currency GetBaseSalary();
	void SetBaseSalary(Currency salary);

	std::chrono::sys_days GetDateOfBirth();
	void SetDateOfBirth(std::chrono::sys_days dateOfBirth);

	std::chrono::sys_days GetDateOfEmployment();
	void SetDateOfEmployment(std::chrono::sys_days dateOfEmployment);

	std::string_view GetCountry();
	void SetCountry(std::string_view country);

	EducationLevel GetEducationLevel();
	void SetEducationLevel(EducationLevel eduLevel);


	FpInt64_2 GetDiscount();
	FpInt64_2 getShippingCosts();

	Currency GetSalary();

};