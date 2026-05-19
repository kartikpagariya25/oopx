#include <iostream>
using namespace std;

int main()
{
    cout<<"----------------------------------------------------------------------------"<<endl;
    // Problem 1: Basic Input
    string studentName;
    int rollNo;
    int age;

    cout << "Enter student name (single word): ";
    cin >> studentName;

    cout << "Enter roll number: ";
    cin >> rollNo;

    cout << "Enter age: ";
    cin >> age;

    cout << "\nName: " << studentName;
    cout << "\nRoll No: " << rollNo;
    cout << "\nAge: " << age << "\n\n";

    cout<<"----------------------------------------------------------------------------"<<endl;
    // Problem 2: Multiple Input
    int a, b, c;

    cout << "Enter three integers: ";
    cin >> a >> b >> c;

    cout << "Sum = " << (a + b + c) << "\n\n";

    cout<<"----------------------------------------------------------------------------"<<endl;
    // Problem 3: Character Input
    char ch1, ch2;

    cout << "Enter a character using cin >> ch: ";
    cin >> ch1;

    cin.ignore();   // clear newline

    cout << "Enter a character using cin.get(): ";
    cin.get(ch2);

    cout << "\nCharacter using cin >> ch: " << ch1;
    cout << "\nCharacter using cin.get(): " << ch2 << "\n\n";

    cout<<"----------------------------------------------------------------------------"<<endl;
    // Problem 4: Full Line Input using getline()
    string collegeName;
    string cityName;

    cin.ignore();   // clear buffer before getline

    cout << "Enter college name: ";
    getline(cin, collegeName);

    cout << "Enter city name: ";
    getline(cin, cityName);

    cout << "\nCollege Name: " << collegeName;
    cout << "\nCity Name: " << cityName << "\n\n";

    cout<<"----------------------------------------------------------------------------"<<endl;
    // Problem 5: Input Validation
    int number;

    cout << "Enter an integer value: ";
    cin >> number;

    if (cin.fail())
    {
        cout << "Error: Invalid input.";
    }
    else
    {
        cout << "Valid input: " << number;
    }

    return 0;
}
