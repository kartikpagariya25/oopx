#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <iomanip>
#include <cmath>
using namespace std;

// -------- Validation Functions --------

bool isValidDimension(double dim) {
    return dim > 0 && isfinite(dim);
}

bool isNumeric(const string &s) {
    if (s.empty()) return false;
    bool hasDecimal = false;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '.') {
            if (hasDecimal) return false;
            hasDecimal = true;
        } else if (!isdigit(s[i])) {
            return false;
        }
    }
    return true;
}

// -------- Base Class --------

class Shape {
protected:
    double dimension1;
    double dimension2;

public:
    Shape() : dimension1(0), dimension2(0) {}

    virtual ~Shape() {}

    // Pure virtual function
    virtual double compute_area() const = 0;

    // Input dimensions with validation
    virtual void inputDimensions() {
        while (true) {
            cout << "Enter First Dimension: ";
            cin >> dimension1;
            if (cin.fail() || !isValidDimension(dimension1)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Dimension must be a positive number!\n";
            } else break;
        }

        while (true) {
            cout << "Enter Second Dimension: ";
            cin >> dimension2;
            if (cin.fail() || !isValidDimension(dimension2)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Dimension must be a positive number!\n";
            } else break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Virtual function to display details
    virtual void displayDetails() const {
        cout << fixed << setprecision(2);
        cout << left << setw(25) << "Dimension 1" << ": " << dimension1 << endl;
        cout << left << setw(25) << "Dimension 2" << ": " << dimension2 << endl;
    }
};

// -------- Derived Class: Triangle --------

class Triangle : public Shape {
private:
    bool isValidTriangle() const {
        // Using dimension1 as base and dimension2 as height
        // For a valid triangle, both dimensions must be positive
        if (dimension1 <= 0 || dimension2 <= 0) {
            return false;
        }
        return true;
    }

public:
    void inputDimensions() override {
        cout << "\n=== TRIANGLE ===\n";
        
        while (true) {
            cout << "Enter Base of Triangle: ";
            cin >> dimension1;
            if (cin.fail() || !isValidDimension(dimension1)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Base must be a positive number!\n";
            } else break;
        }

        while (true) {
            cout << "Enter Height of Triangle: ";
            cin >> dimension2;
            if (cin.fail() || !isValidDimension(dimension2)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Height must be a positive number!\n";
            } else break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    double compute_area() const override {
        // Area of triangle = (1/2) * base * height
        return 0.5 * dimension1 * dimension2;
    }

    void displayDetails() const override {
        cout << fixed << setprecision(2);
        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(25) << "Shape Type" << ": Triangle" << endl;
        cout << left << setw(25) << "Base" << ": " << dimension1 << endl;
        cout << left << setw(25) << "Height" << ": " << dimension2 << endl;
        cout << left << setw(25) << "Area" << ": " << compute_area() << " sq. units" << endl;
        cout << "---------------------------------------------------------------\n";
    }
};

// -------- Derived Class: Rectangle --------

class Rectangle : public Shape {
private:
    bool isValidRectangle() const {
        // For a valid rectangle, both dimensions must be positive
        if (dimension1 <= 0 || dimension2 <= 0) {
            return false;
        }
        return true;
    }

public:
    void inputDimensions() override {
        cout << "\n=== RECTANGLE ===\n";
        
        while (true) {
            cout << "Enter Length of Rectangle: ";
            cin >> dimension1;
            if (cin.fail() || !isValidDimension(dimension1)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Length must be a positive number!\n";
            } else break;
        }

        while (true) {
            cout << "Enter Width of Rectangle: ";
            cin >> dimension2;
            if (cin.fail() || !isValidDimension(dimension2)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Width must be a positive number!\n";
            } else break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    double compute_area() const override {
        // Area of rectangle = length * width
        return dimension1 * dimension2;
    }

    void displayDetails() const override {
        cout << fixed << setprecision(2);
        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(25) << "Shape Type" << ": Rectangle" << endl;
        cout << left << setw(25) << "Length" << ": " << dimension1 << endl;
        cout << left << setw(25) << "Width" << ": " << dimension2 << endl;
        cout << left << setw(25) << "Area" << ": " << compute_area() << " sq. units" << endl;
        cout << "---------------------------------------------------------------\n";
    }
};

// -------- Main Function --------

int main() {
    int choice;
    Shape* shapePtr = nullptr;

    try {
        do {
            cout << "\n========== SHAPE AREA CALCULATOR ==========\n";
            cout << "1. Calculate Triangle Area\n";
            cout << "2. Calculate Rectangle Area\n";
            cout << "3. Exit\n";
            cout << "Enter choice: ";

            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Invalid choice. Please enter 1, 2, or 3.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: {
                    // Dynamic binding: Triangle
                    shapePtr = new Triangle();
                    shapePtr->inputDimensions();
                    shapePtr->displayDetails();
                    delete shapePtr;
                    shapePtr = nullptr;
                    break;
                }

                case 2: {
                    // Dynamic binding: Rectangle
                    shapePtr = new Rectangle();
                    shapePtr->inputDimensions();
                    shapePtr->displayDetails();
                    delete shapePtr;
                    shapePtr = nullptr;
                    break;
                }

                case 3: {
                    cout << "\nExiting Shape Area Calculator. Thank you!\n";
                    break;
                }

                default: {
                    cout << "Error: Invalid choice. Please enter 1, 2, or 3.\n";
                }
            }

        } while (choice != 3);

    } catch (const exception& e) {
        cerr << "\nUnexpected error: " << e.what() << endl;
        if (shapePtr != nullptr) {
            delete shapePtr;
        }
        return 1;
    }

    return 0;
}
