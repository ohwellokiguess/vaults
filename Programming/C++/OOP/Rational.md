---
parent: "[[C++/OOP/in out.md]]"
---
```c
class Rational {
public:
    Rational() = default;
    Rational(int numerator, int denominator)
     : numerator_{numerator}, denominator_{denominator} {}
  
    friend std::istream& operator>>(std::istream& i, Rational& r);
    friend std::ostream& operator<<(std::ostream& o, const Rational& r);

private:
    int numerator_ = 0;
    int denominator_ = 1;
};
  
inline std::istream& operator>>(std::istream& i, Rational& r) {
    int n = 0, d = 0;
    char del = '\0';
  
    if (!(i >> n)) {
        return i;
    }
    if (!(i >> del)) {
        i.clear();
        r = Rational(n);
        return i;
    }
    if (del != '/') {
        i.unget();
        r = Rational(n);
        return i;
    }
    if (!(i >> d)) {
        return i;
    }
    if (d == 0) {
        i.setstate(std::ios::failbit);
        return i;
    }
    r = Rational(n, d);
    return i;
}
  
inline std::ostream& operator<<(std::ostream& o, const Rational& r) {
    if (r.denominator_ == 1) {
        o << r.numerator_;
        return o;
    }
    o << r.numerator_ << " / " << r.denominator_;
    return o;
}
```