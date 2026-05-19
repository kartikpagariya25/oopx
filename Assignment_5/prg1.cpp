#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

class Complex {
private:
    double real;
    double imaginary;

    // Private validation function
    bool isValidNumber(double num) const {
        return isfinite(num);
    }

public:
    // Parameterized Constructor with input validation
    Complex(double r = 0.0, double i = 0.0) {
        if (!isValidNumber(r) || !isValidNumber(i)) {
            throw invalid_argument("Error: Complex number components must be finite real numbers!");
        }
        real = r;
        imaginary = i;
    }

    // Getter functions
    double getReal() const { return real; }
    double getImaginary() const { return imaginary; }

    // Display function with proper formatting
    void display() const {
        cout << fixed << setprecision(2);
        cout << real;
        if (imaginary >= 0) {
            cout << " + " << imaginary << "i";
        } else {
            cout << " - " << abs(imaginary) << "i";
        }
    }

    // Overload + operator for Addition
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imaginary + other.imaginary);
    }

    // Overload - operator for Subtraction
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imaginary - other.imaginary);
    }

    // Overload * operator for Multiplication
    // (a + bi) * (c + di) = (ac - bd) + (ad + bc)i
    Complex operator*(const Complex& other) const {
        double newReal = (real * other.real) - (imaginary * other.imaginary);
        double newImaginary = (real * other.imaginary) + (imaginary * other.real);
        return Complex(newReal, newImaginary);
    }
};

int main() {
    try {
        cout << "\n========== Complex Number Operations ==========" << endl;

        // Create complex numbers with parameterized constructor
        Complex c1(3.0, 4.0);
        Complex c2(1.0, 2.0);

        cout << "\nComplex Number 1 (C1): ";
        c1.display();
        cout << endl;

        cout << "Complex Number 2 (C2): ";
        c2.display();
        cout << endl;

        // Addition
        cout << "\n--- ADDITION (C1 + C2) ---" << endl;
        Complex addition = c1 + c2;
        c1.display();
        cout << " + ";
        c2.display();
        cout << " = ";
        addition.display();
        cout << endl;

        // Subtraction
        cout << "\n--- SUBTRACTION (C1 - C2) ---" << endl;
        Complex subtraction = c1 - c2;
        c1.display();
        cout << " - ";
        c2.display();
        cout << " = ";
        subtraction.display();
        cout << endl;

        // Multiplication
        cout << "\n--- MULTIPLICATION (C1 * C2) ---" << endl;
        Complex multiplication = c1 * c2;
        c1.display();
        cout << " * ";
        c2.display();
        cout << " = ";
        multiplication.display();
        cout << endl;

        // Additional test cases
        cout << "\n========== Additional Test Cases ==========" << endl;
        Complex c3(2.0, -3.0);
        Complex c4(1.0, 1.0);

        cout << "\nC3: ";
        c3.display();
        cout << endl;

        cout << "C4: ";
        c4.display();
        cout << endl;

        cout << "\nC3 + C4 = ";
        (c3 + c4).display();
        cout << endl;

        cout << "C3 - C4 = ";
        (c3 - c4).display();
        cout << endl;

        cout << "C3 * C4 = ";
        (c3 * c4).display();
        cout << endl;

        cout << "\n==========================================" << endl;

    } catch (const invalid_argument& e) {
        cerr << "\n" << e.what() << endl;
        return 1;
    } catch (const exception& e) {
        cerr << "\nUnexpected error: " << e.what() << endl;
        return 1;
    }

    return 0;
}