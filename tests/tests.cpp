// tests.cpp : Source file for your target.
//
#include "catch_amalgamated.hpp"
#include "Employee.h"
#include <chrono>

struct TimeContainer {
	std::chrono::years years;
	std::chrono::months months;
	std::chrono::days days;
	TimeContainer(int _years, int _months, int _days) : years(_years), months(_months), days(_days)
	{

	}
};

TEST_CASE("SetCprNumberValidTests") {
	CPRNumber input = GENERATE(
		CPRNumber{'5', '1', '4', '4', '6', '6', '1', '0', '2', '1'}

	);
	Employee e;

	REQUIRE_NOTHROW(e.SetCprNumber(input));
	REQUIRE(e.GetCprNumber() == std::string_view(input.data(), input.size()));
}

TEST_CASE("SetCprNumberInvalidTests") {
	CPRNumber input = GENERATE(
		CPRNumber{ '\0', '1', '4', '4', '6', '6', '1', '0', '2', '1' }, // null terminator
		CPRNumber{ '1', '1', '4', '4', '6', 'N', '1', '0', '2', '1' }, // letter
		CPRNumber{ '8', '1', '4', '4', '6', '6', '\n', '0', '2', '1' }, // newline
		CPRNumber{ '8', '1', '4', '4', '6', '6', ' ', '0', '2', '1' } // space

	);
	Employee e;
	REQUIRE_THROWS_AS(e.SetCprNumber(input), std::invalid_argument);
}


TEST_CASE("SetFirstNameValidTests") {
	std::string input = GENERATE_COPY(
		"A", // boundary
		"Ab" // boundary
		"Joshua McGraham", // middle value, with space
		"Mary-Ann", // middle value, with dash
		"asdadsfsdfsowkfdfgjkkasdmskaa", // boundary
		"asdadsfsdfsowkfdfgjkkasdmskaab", // boundary
		"Ø" // egde case, scaaary non-ASCII character

	);
	Employee e;

	REQUIRE_NOTHROW(e.SetFirstName(input));
	REQUIRE(e.GetFirstName() == input);
}

TEST_CASE("SetFirstNameInvalidTests") {
	std::string input = GENERATE_COPY(
		"", // boundary
		"asdadsfsdfsowkfdfgjkkasdmskaabc", // boundary, 31 chars
		"Joshua\n McGraham", // egde case: null terminator
		"Joshua\n McGraham", // egde case: newline
		"Joshua245 McGraham" // egde case: numbers

	);
	Employee e;
	REQUIRE_THROWS_AS(e.SetFirstName(input), std::invalid_argument);
}





TEST_CASE("SetLastNameValidTests") {
	std::string input = GENERATE_COPY(
		"A", // boundary
		"Ab" // boundary
		"Joshua McGraham", // middle value, with space
		"Mary-Ann", // middle value, with dash
		"asdadsfsdfsowkfdfgjkkasdmskaa", // boundary
		"asdadsfsdfsowkfdfgjkkasdmskaab", // boundary
		"Ø" // egde case, scaaary non-ASCII character

	);
	Employee e;

	REQUIRE_NOTHROW(e.SetLastName(input));
	REQUIRE(e.GetLastName() == input);
}

TEST_CASE("SetLastNameInvalidTests") {
	std::string input = GENERATE_COPY(
		"", // boundary
		"asdadsfsdfsowkfdfgjkkasdmskaabc", // boundary, 31 chars
		"Joshua\n McGraham", // egde case: tab char
		"Joshua\n McGraham", // egde case: newline
		"Joshua245 McGraham" // egde case: numbers

	);
	Employee e;
	REQUIRE_THROWS_AS(e.SetLastName(input), std::invalid_argument);
}





TEST_CASE("SetDepartmentValidTests") {
	Department input = GENERATE(
		Department::Finance,
		Department::GeneralServices,
		Department::HR,
		Department::IT,
		Department::Sales

	);
	Employee e;

	REQUIRE_NOTHROW(e.SetDepartment(input));
	REQUIRE(e.GetDepartment() == input);
}


TEST_CASE("SetDepartmentInvalidTests") {
	Department input = GENERATE(
		Department(5), // boundary
		Department(6),// boundary
		Department(46),// middle val
		Department(254), // boundary
		Department(255) // boundary

	);
	Employee e;

	REQUIRE_THROWS_AS(e.SetDepartment(input), std::invalid_argument);
}







TEST_CASE("SetEducationLevelsValidTests") {
	EducationLevel input = GENERATE(
		EducationLevel::None,
		EducationLevel::Primary,
		EducationLevel::Secondary,
		EducationLevel::Tertiary

	);
	Employee e;

	REQUIRE_NOTHROW(e.SetEducationLevel(input));
	REQUIRE(e.GetEducationLevel() == input);
}


TEST_CASE("SetEducationLevelInvalidTests") {
	EducationLevel input = GENERATE(
		EducationLevel(4), // boundary
		EducationLevel(5),// boundary
		EducationLevel(46),// middle val
		EducationLevel(254), // boundary
		EducationLevel(255) // boundary

	);
	Employee e;

	REQUIRE_THROWS_AS(e.SetEducationLevel(input), std::invalid_argument);
}







TEST_CASE("SetBaseSalaryValidTests") {
	Currency input = GENERATE(
		Currency{ 20000.0}, // boundary
		Currency{ 20000.01 },// boundary
		Currency{ 54343.12 }, // middle val
		Currency{ 99999.99 },// boundary
		Currency{ 100000.00 }// boundary

	);
	Employee e;

	REQUIRE_NOTHROW(e.SetBaseSalary(input));
	REQUIRE(e.GetBaseSalary() == input);
}


TEST_CASE("SetBaseSalaryInvalidTests") {
	Currency input = GENERATE(
		Currency{ 19999.99 }, // boundary
		Currency{ 19999.98 },// boundary
		Currency{ 0.0 }, // boyndary
		Currency{ -34354.34 },// middle val
		Currency{ -0.01 },// boundary
		Currency{ -0.02 }// boundary

	);
	Employee e;

	REQUIRE_THROWS_AS(e.SetBaseSalary(input), std::invalid_argument);
}



//TEST_CASE("SetDOBValidTests") {
//	TimeContainer input = GENERATE(
//		TimeContainer{18, 0, 0}, // boundary
//		TimeContainer{ 18, 0, 1 }, // boundary
//		TimeContainer{ 34, 12, 10 } // boundary
//
//	);
//	Employee e;
//
//	std::chrono::sys_days actuaDate = TodaySysDays() + input.months;
//	REQUIRE_NOTHROW(e.SetDateOfBirth(actuaDate));
//	REQUIRE(e.GetDateOfBirth() == actuaDate);
//}







TEST_CASE("GetSalaryValidTests") {

}