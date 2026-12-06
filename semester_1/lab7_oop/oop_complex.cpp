#include "oop_complex.h"

#include <cmath>

Complex::Complex(double re, double im) : re_(re), im_(im) {
}

double Complex::Real() const {
    return re_;
}

double Complex::Imag() const {
    return im_;
}

void Complex::Real(double re) {
    re_ = re;
}

void Complex::Imag(double im) {
    im_ = im;
}

double Complex::Abs() const {
    return std::hypot(re_, im_);
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-re_, -im_);
}

Complex& Complex::operator+=(const Complex& rhs) {
    re_ += rhs.re_;
    im_ += rhs.im_;
    return *this;
}

Complex& Complex::operator-=(const Complex& rhs) {
    re_ -= rhs.re_;
    im_ -= rhs.im_;
    return *this;
}

Complex& Complex::operator*=(const Complex& rhs) {
    double new_re = re_ * rhs.re_ - im_ * rhs.im_;
    double new_im = re_ * rhs.im_ + im_ * rhs.re_;
    re_ = new_re;
    im_ = new_im;
    return *this;
}

Complex& Complex::operator/=(const Complex& rhs) {
    double denom = rhs.re_ * rhs.re_ + rhs.im_ * rhs.im_;
    double new_re = (re_ * rhs.re_ + im_ * rhs.im_) / denom;
    double new_im = (im_ * rhs.re_ - re_ * rhs.im_) / denom;
    re_ = new_re;
    im_ = new_im;
    return *this;
}

Complex operator+(Complex lhs, const Complex& rhs) {
    lhs += rhs;
    return lhs;
}

Complex operator-(Complex lhs, const Complex& rhs) {
    lhs -= rhs;
    return lhs;
}

Complex operator*(Complex lhs, const Complex& rhs) {
    lhs *= rhs;
    return lhs;
}

Complex operator/(Complex lhs, const Complex& rhs) {
    lhs /= rhs;
    return lhs;
}

bool operator==(const Complex& lhs, const Complex& rhs) {
    constexpr double kEps = 1e-9;
    return std::abs(lhs.Real() - rhs.Real()) < kEps &&
           std::abs(lhs.Imag() - rhs.Imag()) < kEps;
}

bool operator!=(const Complex& lhs, const Complex& rhs) {
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& out, const Complex& z) {
    out << z.Real();
    if (z.Imag() >= 0) {
        out << '+' << z.Imag() << 'i';
    } else {
        out << z.Imag() << 'i';
    }
    return out;
}

std::istream& operator>>(std::istream& in, Complex& z) {
    double re = 0.0;
    double im = 0.0;
    if (in >> re >> im) {
        z.Real(re);
        z.Imag(im);
    }
    return in;
}
