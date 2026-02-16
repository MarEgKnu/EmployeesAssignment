#pragma once
#include <type_traits>
#include <string>







template<typename T>
static constexpr inline T pown(T x, unsigned p) {
	T result = 1;

	while (p) {
		if (p & 0x1) {
			result *= x;
		}
		x *= x;
		p >>= 1;
	}

	return result;
}

template<typename NumericType, size_t DecimalDigits>
constexpr bool IsDecimalDigitCountValid() {
	if (DecimalDigits == 0) {
		return false;
	}
	if constexpr (std::is_same<NumericType, uint8_t>::value || std::is_same<NumericType, int8_t>::value) {
		return DecimalDigits <= 3;
	}
	if constexpr (std::is_same<NumericType, uint16_t>::value || std::is_same<NumericType, int16_t>::value) {
		return DecimalDigits <=  10;
	}
	if constexpr (std::is_same<NumericType, int64_t>::value) {
		return DecimalDigits <=  19;
	}
	if constexpr (std::is_same<NumericType, uint64_t>::value) {
		return DecimalDigits <=  20;
	}
}

template<typename NumericType, size_t DecimalDigits>
class FixedPointDecimal {
	static_assert(IsDecimalDigitCountValid<NumericType, DecimalDigits>());
	static constexpr size_t DIVISOR =  pown(10, DecimalDigits);
private:
	NumericType value;


public:
	constexpr FixedPointDecimal(const NumericType _rawValue) : value(_rawValue)
	{

	}
	constexpr FixedPointDecimal(const double _value)
	{
		value = static_cast<NumericType>(_value * DIVISOR);
	}
	constexpr FixedPointDecimal()
	{

	}
	std::string to_string() {
		std::string result = std::to_string(value / DIVISOR);
		if(DecimalDigits >= result.length()) {
			result.insert(0, "0.");
		}
		else {
			result.insert(result.length() - DecimalDigits, '.');
		}
	}
	FixedPointDecimal operator+(const FixedPointDecimal& n)
	{
		return FixedPointDecimal(value + n.value);
	}
	FixedPointDecimal operator+(const int& n)
	{
		return FixedPointDecimal(static_cast<NumericType>(value + (n * DIVISOR)));
	}
	FixedPointDecimal operator-(FixedPointDecimal const& n)
	{
		return FixedPointDecimal(value - n.value);
	}
	FixedPointDecimal operator-(int const& n)
	{
		return FixedPointDecimal(static_cast<NumericType>(value - (n * DIVISOR)));
	}
	FixedPointDecimal operator*(FixedPointDecimal const& n)
	{
		return FixedPointDecimal(static_cast<NumericType>((value * n.value) / DIVISOR));
	}
	FixedPointDecimal operator*(int const& n)
	{
		return FixedPointDecimal(value * n);
	}
	FixedPointDecimal operator/(FixedPointDecimal const& n)
	{
		return FixedPointDecimal(value / n.value);
	}
	FixedPointDecimal operator/(int const& n)
	{
		return FixedPointDecimal(static_cast<NumericType>(value / (n * DIVISOR)));
	}
	bool operator == (const FixedPointDecimal&) const = default;
	bool operator != (const FixedPointDecimal&) const = default;
	bool operator > (const FixedPointDecimal& n) const {
		return value > n.value;
	}
	bool operator < (const FixedPointDecimal& n) const {
		return value < n.value;
	}
	bool operator <= (const FixedPointDecimal& n) const {
		return value <= n.value;
	}
	bool operator >= (const FixedPointDecimal& n) const {
		return value >= n.value;
	}

	FixedPointDecimal& operator=(const FixedPointDecimal& n) {
		value = n.value; return *this;
	}
};

using FpInt64_2 = FixedPointDecimal<int64_t, 2>;

using Currency = FpInt64_2;