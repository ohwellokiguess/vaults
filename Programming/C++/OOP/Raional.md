---
parent: "[[C++/OOP/Operator overloading.md]]"
---
```
#pragma once
#include <cstdlib>
#include <numeric>
#include <iostream>
#include <compare>
  
using namespace std::literals;
  
class Rational {
public:
// Constructors
	// default
    Rational() = default;

	// only num
    Rational(int num) : numerator_(num) {}
	
	// num and den
    Rational(int num, int den) : numerator_(num), denominator_(den) {
        if (denominator_ == 0) {
            std::abort();
        }
        Reduction();
    }
    
    // copy
    Rational(const Rational& rat) :
        numerator_(rat.numerator_),
        denominator_(rat.denominator_)
    {}

// Methods
	// reduce
    void Reduction() {
        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
        const int divisor = std::gcd(numerator_, denominator_);
        numerator_ /= divisor;
        denominator_ /= divisor;
    }
    
    // return num
    int GetNumerator() const {
        return numerator_;
    }
  
	// return den
    int GetDenominator() const {
        return denominator_;
    }
	
	// invert
    Rational Inv() const {
        return Rational{denominator_, numerator_};
    }
	
// Overloads
// Arithmetics
	// +a
    Rational operator+() const {
        return *this;
    }
	
	// -a
    Rational operator-() const {
        return {-numerator_, denominator_};
    }
  
	// a + b
    Rational operator+(const Rational& other) const {
        return {numerator_ * other.denominator_ +
                other.numerator_ * denominator_,
                denominator_ * other.denominator_};
    }
	
	// a - b
    Rational operator-(const Rational& other) const {
        return *this + -other;
    }
  
	// a * b
    Rational operator*(const Rational& other) const {
        return {numerator_ * other.numerator_,
                denominator_ * other.denominator_};
    }
  
	// a / b
    Rational operator/(const Rational& other) const {
        return *this * other.Inv();
    }

// Assignment
	// a = b
    Rational& operator=(const Rational& other) = default;
    
// Compund assignment
	// a += b
    Rational& operator+=(const Rational& other) {
        *this = *this + other;
        return *this;
    }
  
	// a -= b
    Rational& operator-=(const Rational& other) {
        *this = *this - other;
        return *this;
    }
  
	// a *= b
    Rational& operator*=(const Rational& other) {
        *this = *this * other;
        return *this;
    }
  
	// a /= b
    Rational& operator/=(const Rational& other) {
        *this = *this / other;
        return *this;
    }
  
private:
    int numerator_ = 0;
    int denominator_ = 1;
};

// Stream in(out)put overload
// output
inline std::ostream& operator<<(std::ostream& o, const Rational& r) {
    o << r.GetNumerator();
    if (r.GetDenominator() == 1) {
        return o;
    }
    o << " / "s << r.GetDenominator();
    return o;
}

// input
inline std::istream& operator>>(std::istream& i, Rational& r) {
    int n{}, d{};
    char del{};
  
    if (!(i >> n)) {
        return i;
    }
    if (!(i >> del)) {
        i.clear();
        r = Rational{n};
        return i;
    }
    if (del != '/') {
        i.unget();
        r = Rational{n};
        return i;
    }
    if (!(i >> d)) {
        return i;
    }
    if (d == 0) {
        i.setstate(std::ios::failbit);
        return i;
    }
    r = Rational{n, d};
    return i;
}

// Comparison overload
// equality
inline auto operator==(const Rational& lhs, const Rational& rhs) {
    return lhs.GetNumerator() * rhs.GetDenominator() == lhs.GetDenominator() * rhs.GetNumerator();
}

// spaceship
inline auto operator<=>(const Rational& lhs, const Rational& rhs) {
    return lhs.GetNumerator() * rhs.GetDenominator() <=> lhs.GetDenominator() * rhs.GetNumerator();
}
```