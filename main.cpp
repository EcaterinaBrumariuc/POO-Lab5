#include <iostream>
#include <cmath>
using namespace std;

class Complex {
private:
    double re;
    double im;

public:
    // Constructori
    Complex(double r = 0, double i = 0) : re(r), im(i) {}

    // Constructor de copiere implicit
    Complex(const Complex &c) : re(c.re), im(c.im) {}

    // Getter pentru membri privați
    double getRe() const { return re; }
    double getIm() const { return im; }

    // Metode pentru modul și conjugat
    double modul() const {
        return sqrt(re * re + im * im);
    }

    Complex conjugat() const {
        return Complex(re, -im);
    }

    // Supraincarcare operatori între două Complex
    Complex operator+(const Complex &c) const { return Complex(re + c.re, im + c.im); }
    Complex operator-(const Complex &c) const { return Complex(re - c.re, im - c.im); }
    Complex operator*(const Complex &c) const { return Complex(re * c.re - im * c.im, re * c.im + im * c.re); }
    Complex operator/(const Complex &c) const {
        double denom = c.re * c.re + c.im * c.im;
        return Complex((re * c.re + im * c.im) / denom, (im * c.re - re * c.im) / denom);
    }

    // Supraincarcare operatori între Complex și double
    Complex operator+(double d) const { return Complex(re + d, im); }
    Complex operator-(double d) const { return Complex(re - d, im); }
    Complex operator*(double d) const { return Complex(re * d, im * d); }
    Complex operator/(double d) const { return Complex(re / d, im / d); }

    // Operatori de comparare
    bool operator==(const Complex &c) const { return re == c.re && im == c.im; }
    bool operator!=(const Complex &c) const { return !(*this == c); }

    // Friend function pentru << 
    friend ostream& operator<<(ostream &out, const Complex &c) {
        out << c.re;
        if(c.im >= 0) out << " + " << c.im << "i";
        else out << " - " << -c.im << "i";
        return out;
    }

    // Friend function pentru citire >>
    friend istream& operator>>(istream &in, Complex &c) {
        cout << "Partea reala: ";
        in >> c.re;
        cout << "Partea imaginara: ";
        in >> c.im;
        return in;
    }
};

// Supraincarcare operatori double + Complex (operand stâng double)
Complex operator+(double d, const Complex &c) { return Complex(d + c.getRe(), c.getIm()); }
Complex operator-(double d, const Complex &c) { return Complex(d - c.getRe(), -c.getIm()); }
Complex operator*(double d, const Complex &c) { return Complex(d * c.getRe(), d * c.getIm()); }
Complex operator/(double d, const Complex &c) { 
    double denom = c.getRe() * c.getRe() + c.getIm() * c.getIm();
    return Complex((d * c.getRe()) / denom, (-d * c.getIm()) / denom);
}

int main() {
    Complex c1, c2;
    double x;

    cout << "Introduceti primul numar complex c1:\n";
    cin >> c1;

    cout << "Introduceti al doilea numar complex c2:\n";
    cin >> c2;

    cout << "Introduceti un numar real x: ";
    cin >> x;

    cout << "\nc1 = " << c1 << endl;
    cout << "c2 = " << c2 << endl;

    cout << "c1 + c2 = " << c1 + c2 << endl;
    cout << "c1 - c2 = " << c1 - c2 << endl;
    cout << "c1 * c2 = " << c1 * c2 << endl;
    cout << "c1 / c2 = " << c1 / c2 << endl;

    cout << "c1 + x = " << c1 + x << endl;
    cout << "x + c2 = " << x + c2 << endl;

    cout << "Modulul lui c1 = " << c1.modul() << endl;
    cout << "Conjugatul lui c2 = " << c2.conjugat() << endl;

    cout << "c1 == c2? " << (c1 == c2 ? "Da" : "Nu") << endl;
    cout << "c1 != c2? " << (c1 != c2 ? "Da" : "Nu") << endl;

    return 0;
}
