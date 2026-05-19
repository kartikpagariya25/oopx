/*
Assignment 12 - Problem Statement:
Implement a C++ program using an STL collection class (vector) to count
how many elements satisfy a selected property.

Supported properties:
1) Even numbers
2) Odd numbers
3) Prime numbers
4) Palindrome numbers

Program requirements:
a) Accept input elements from user
b) Let user choose a property from a menu
c) Display count of elements satisfying that property
*/

// Kartik Pagariya Roll-32 PRN: 12520029
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

//Property Functions

// Check Even
bool isEven(int n) {
    return n % 2 == 0;
}

// Check Odd
bool isOdd(int n) {
    return n % 2 != 0;
}

// Check Prime
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;

    if (n % 2 == 0) return false;

    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0)
            return false;
    }
    return true;
}

// Check Palindrome
bool isPalindrome(int n) {
    if (n < 0) return false;

    int original = n, reversed = 0;

    while (n > 0) {
        reversed = reversed * 10 + (n % 10);
        n /= 10;
    }

    return original == reversed;
}

//Generic Count Function
int countProperty(const vector<int>& arr, bool (*func)(int)) {
    int count = 0;

    for (int num : arr) {
        if (func(num)) {
            count++;
        }
    }

    return count;
}

//Main Function
int main() {
    int n;

    // Input validation for size
    while (true) {
        cout << "Enter number of elements: ";
        cin >> n;

        if (cin.fail() || n <= 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a positive integer.\n";
        } else {
            break;
        }
    }

    vector<int> arr(n);

    // Input elements with validation
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        while (true) {
            cout << "Element " << i + 1 << ": ";
            cin >> arr[i];

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Enter an integer.\n";
            } else {
                break;
            }
        }
    }

    int choice;

    while (true) {
        cout << "\nChoose property to count:\n";
        cout << "1. Even Numbers\n";
        cout << "2. Odd Numbers\n";
        cout << "3. Prime Numbers\n";
        cout << "4. Palindromes\n";
        cout << "0. Exit\n";
        cout << "Enter choice (0-4): ";

        cin >> choice;

        if (cin.fail() || choice < 0 || choice > 4) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting program.\n";
            break;
        }

        int result = 0;

        // Apply selected property
        switch (choice) {
            case 1:
                result = countProperty(arr, isEven);
                cout << "Count of Even numbers: ";
                break;

            case 2:
                result = countProperty(arr, isOdd);
                cout << "Count of Odd numbers: ";
                break;

            case 3:
                result = countProperty(arr, isPrime);
                cout << "Count of Prime numbers: ";
                break;

            case 4:
                result = countProperty(arr, isPalindrome);
                cout << "Count of Palindromes: ";
                break;
        }

        cout << result << endl;
    }

    return 0;
}