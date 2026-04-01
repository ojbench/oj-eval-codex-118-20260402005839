// Implementation of fraction template per ACMOJ 2558 Fraction
#include <iostream>
#include <stdexcept>

struct divided_by_zero final : std::exception {
public:
    divided_by_zero() = default;
    ~divided_by_zero() = default;
    const char *what() const noexcept override { return "Divided by zero!"; }
};

template <typename _Tp>
static inline _Tp _abs_val(_Tp x) { return x < 0 ? -x : x; }

template <typename _Tp>
static inline _Tp _gcd(_Tp a, _Tp b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) { _Tp r = a % b; a = b; b = r; }
    return a;
}

template <typename _Tp>
struct fraction {
private:
    _Tp num; // numerator
    _Tp den; // denominator (always > 0 after normalize)

    inline void normalize() {
        if (den == _Tp()) throw divided_by_zero();
        if (num == _Tp()) { den = _Tp(1); return; }
        _Tp g = _gcd(_abs_val(num), _abs_val(den));
        if (g != _Tp()) { num /= g; den /= g; }
        if (den < _Tp()) { num = -num; den = -den; }
    }

public:
    // Constructors
    fraction() : num(_Tp()), den(_Tp(1)) {}
    fraction(_Tp x) : num(x), den(_Tp(1)) {}
    fraction(_Tp x, _Tp y) : num(x), den(y) { normalize(); }

    // Arithmetic operators
    fraction operator + (const fraction &rhs) const {
        fraction r;
        // (a/b) + (c/d) = (ad + bc)/bd
        r.num = num * rhs.den + den * rhs.num;
        r.den = den * rhs.den;
        r.normalize();
        return r;
    }
    fraction operator - (const fraction &rhs) const {
        fraction r;
        r.num = num * rhs.den - den * rhs.num;
        r.den = den * rhs.den;
        r.normalize();
        return r;
    }
    fraction operator * (const fraction &rhs) const {
        fraction r;
        r.num = num * rhs.num;
        r.den = den * rhs.den;
        r.normalize();
        return r;
    }
    fraction operator / (const fraction &rhs) const {
        fraction r;
        r.num = num * rhs.den;
        r.den = den * rhs.num;
        r.normalize();
        return r;
    }

    static inline _Tp ipow(_Tp base, long long exp) {
        // exp can be negative; handle outside for numerator/denominator
        _Tp res = _Tp(1);
        while (exp > 0) {
            if (exp & 1LL) res = res * base;
            base = base * base;
            exp >>= 1LL;
        }
        return res;
    }

    fraction operator ^ (long long k) const {
        if (k == 0) return fraction(_Tp(1), _Tp(1));
        if (num == _Tp()) {
            if (k < 0) throw divided_by_zero();
            return fraction(_Tp(), _Tp(1));
        }
        if (k > 0) {
            return fraction(ipow(num, k), ipow(den, k));
        } else { // k < 0
            // invert and raise |k|
            return fraction(ipow(den, -k), ipow(num, -k));
        }
    }

    fraction &operator += (const fraction &rhs) { return *this = *this + rhs; }
    fraction &operator -= (const fraction &rhs) { return *this = *this - rhs; }
    fraction &operator *= (const fraction &rhs) { return *this = *this * rhs; }
    fraction &operator /= (const fraction &rhs) { return *this = *this / rhs; }
    fraction &operator ^= (long long k) { return *this = *this ^ k; }

    explicit operator double() const {
        // cast via double to avoid integer division
        return static_cast<double>(num) / static_cast<double>(den);
    }
    explicit operator bool() const { return num != _Tp(); }

    friend bool operator == (const fraction &a, const fraction &b) {
        // assume normalized
        return a.num == b.num && a.den == b.den;
    }
    friend bool operator < (const fraction &a, const fraction &b) {
        // compare a.num/a.den < b.num/b.den -> cross-multiply
        return a.num * b.den < b.num * a.den;
    }

    friend std::ostream & operator << (std::ostream &os, const fraction &f) {
        os << f.num << '/' << f.den;
        return os;
    }
};

