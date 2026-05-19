#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <cctype>
#include <limits>
using namespace std;

// Number Properties
bool isEven(int x) {
    return x % 2 == 0;
}

bool isOdd(int x) {
    return x % 2 != 0;
}

bool isPrime(int x) {
    if (x <= 1) return false;

    int limit = sqrt(x);
    for (int i = 2; i <= limit; i++) {
        if (x % i == 0)
            return false;
    }
    return true;
}

bool isPalindrome(int x) {     // number palindrome
    if (x < 0) return false;

    int original = x;
    int rev = 0;

    while (x > 0) {
        rev = rev * 10 + (x % 10);
        x /= 10;
    }
    return original == rev;
}

// String Palindrome (case-insensitive)
bool isStringPalindrome(string s) {
    int left = 0;
    int right = s.length() - 1;

    while (left < right) {
        if (tolower(s[left]) != tolower(s[right])) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

// Generic Counter
template <typename T, typename Func>
int countElements(vector<T> &v, Func condition) {
    int count = 0;

    for (int i = 0; i < v.size(); i++) {
        if (condition(v[i])) {
            count++;
        }
    }
    return count;
}

// Main
int main() {

    int n;

    // Input for integers
    while (true) {
        cout << "Enter number of integer elements: ";
        cin >> n;

        if (cin.fail() || n <= 0) {
            cout << "Invalid input! Please enter a positive integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            break;
        }
    }

    vector<int> v;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        int x;

        while (true) {
            cout << "Element " << i + 1 << ": ";
            cin >> x;

            if (cin.fail()) {
                cout << "Invalid input! Please enter integers only.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                break;
            }
        }

        v.push_back(x);
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Input for string
    int m;

    while (true) {
        cout << "\nEnter number of string elements: ";
        cin >> m;

        if (cin.fail() || m <= 0) {
            cout << "Invalid input! Please enter a positive integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    vector<string> texts;

    cout << "Enter string elements:\n";
    for (int i = 0; i < m; i++) {
        string s;

        while (true) {
            cout << "Text " << i + 1 << ": ";
            getline(cin, s);

            if (s.empty()) {
                cout << "Empty input not allowed. Try again.\n";
            } else {
                break;
            }
        }

        texts.push_back(s);
    }

    // Menu
    int choice;

    do {
        cout << "\n============================\n";
        cout << "Choose property:\n";
        cout << "1. Even\n2. Odd\n3. Prime\n4. Number Palindrome\n";
        cout << "5. String Palindrome\n6. Exit\n";

        while (true) {
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cout << "Invalid input! Enter a valid choice.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                break;
            }
        }

        int result = 0;

        switch (choice) {
            case 1:
                result = countElements(v, isEven);
                cout << "Count of Even numbers = " << result << endl;
                break;

            case 2:
                result = countElements(v, isOdd);
                cout << "Count of Odd numbers = " << result << endl;
                break;

            case 3:
                result = countElements(v, isPrime);
                cout << "Count of Prime numbers = " << result << endl;
                break;

            case 4:
                result = countElements(v, isPalindrome);
                cout << "Count of Number Palindromes = " << result << endl;
                break;

            case 5: {
                int count = 0;
                cout << "\nPalindrome Strings:\n";

                for (string s : texts) {
                    if (isStringPalindrome(s)) {
                        cout << s << endl;
                        count++;
                    }
                }

                cout << "Total Palindrome Strings = " << count << endl;
                break;
            }

            case 6:
                cout << "Exiting prg...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}