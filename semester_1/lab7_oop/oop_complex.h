#pragma once

#include <istream>
#include <ostream>

class Complex {
public:
    Complex(double re = 0.0, double im = 0.0);
    Complex(const Complex& other) = default;
    Complex& operator=(const Complex& other) = default;

    double Real() const;
    double Imag() const;
    void Real(double re);
    void Imag(double im);

    double Abs() const;

    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& rhs);
    Complex& operator-=(const Complex& rhs);
    Complex& operator*=(const Complex& rhs);
    Complex& operator/=(const Complex& rhs);

private:
    double re_ = 0.0;
    double im_ = 0.0;
};

Complex operator+(Complex lhs, const Complex& rhs);
Complex operator-(Complex lhs, const Complex& rhs);
Complex operator*(Complex lhs, const Complex& rhs);
Complex operator/(Complex lhs, const Complex& rhs);

bool operator==(const Complex& lhs, const Complex& rhs);
bool operator!=(const Complex& lhs, const Complex& rhs);

std::ostream& operator<<(std::ostream& out, const Complex& z);
std::istream& operator>>(std::istream& in, Complex& z);
