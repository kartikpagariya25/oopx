#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

// Reads and validates a positive integer.
int readPositiveInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value <= 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a positive integer.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}

// Reads and validates any integer value.
int readInt(const string &prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter an integer.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}

// Returns true if n is prime.
bool isPrime(int n)
{
    if (n <= 1)
    {
        return false;
    }
    if (n == 2)
    {
        return true;
    }
    if (n % 2 == 0)
    {
        return false;
    }

    int limit = static_cast<int>(sqrt(n));
    for (int i = 3; i <= limit; i += 2)
    {
        if (n % i == 0)
        {
            return false;
        }
    }
    return true;
}

// Converts a string to lowercase alphanumeric form for robust palindrome checks.
string normalizeText(const string &text)
{
    string normalized;
    normalized.reserve(text.size());

    for (unsigned char ch : text)
    {
        if (isalnum(ch))
        {
            normalized.push_back(static_cast<char>(tolower(ch)));
        }
    }

    return normalized;
}

// Returns true if a text is palindrome after normalization.
bool isTextPalindrome(const string &text)
{
    string normalized = normalizeText(text);
    if (normalized.empty())
    {
        return false;
    }

    size_t left = 0;
    size_t right = normalized.size() - 1;

    while (left < right)
    {
        if (normalized[left] != normalized[right])
        {
            return false;
        }
        left++;
        right--;
    }

    return true;
}

// Generic counter using STL algorithm with any predicate.
template <typename T, typename Predicate>
int countByProperty(const vector<T> &values, Predicate condition)
{
    return static_cast<int>(count_if(values.begin(), values.end(), condition));
}

// Displays integer vector.
void displayNumbers(const vector<int> &numbers)
{
    cout << "Numbers: ";
    for (int value : numbers)
    {
        cout << value << " ";
    }
    cout << "\n";
}

// Displays text vector.
void displayTexts(const vector<string> &texts)
{
    cout << "Texts: ";
    for (const string &text : texts)
    {
        cout << '"' << text << '"' << " ";
    }
    cout << "\n";
}

int main()
{
    cout << "=== Property Counter Using STL Vector ===\n\n";

    // Vector 1: Numeric collection for even/odd/prime checks.
    int nNumbers = readPositiveInt("Enter number of numeric elements: ");
    vector<int> numbers;
    numbers.reserve(nNumbers);

    cout << "Enter " << nNumbers << " integer elements:\n";
    for (int i = 0; i < nNumbers; i++)
    {
        numbers.push_back(readInt("Element " + to_string(i + 1) + ": "));
    }

    // Vector 2: Separate text collection for palindrome checks.
    int nTexts = readPositiveInt("\nEnter number of text elements for palindrome check: ");
    vector<string> texts;
    texts.reserve(nTexts);

    cout << "Enter " << nTexts << " text elements:\n";
    for (int i = 0; i < nTexts; i++)
    {
        string input;
        cout << "Text " << (i + 1) << ": ";
        getline(cin, input);
        if (input.empty())
        {
            i--;
            cout << "Input cannot be empty. Please enter again.\n";
            continue;
        }
        texts.push_back(input);
    }

    int choice;
    do
    {
        cout << "\n===== MENU =====\n";
        cout << "1. Count Even Numbers\n";
        cout << "2. Count Odd Numbers\n";
        cout << "3. Count Prime Numbers\n";
        cout << "4. Count Palindrome Texts\n";
        cout << "5. Display All Input Data\n";
        cout << "0. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
            cout << "Count of even numbers: "
                 << countByProperty(numbers, [](int x)
                                    { return x % 2 == 0; })
                 << "\n";
            break;

        case 2:
            cout << "Count of odd numbers: "
                 << countByProperty(numbers, [](int x)
                                    { return x % 2 != 0; })
                 << "\n";
            break;

        case 3:
            cout << "Count of prime numbers: "
                 << countByProperty(numbers, isPrime)
                 << "\n";
            break;

        case 4:
            cout << "Count of palindrome texts: "
                 << countByProperty(texts, isTextPalindrome)
                 << "\n";
            break;

        case 5:
            displayNumbers(numbers);
            displayTexts(texts);
            break;

        case 0:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
