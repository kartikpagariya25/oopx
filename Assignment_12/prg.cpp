/* Program to:
1) Take size and elements from user
2) Store them in a vector
3) Display all vector elements */

// Kartik Pagariya Roll-32 PRN: 12520029

#include <iostream>
#include <vector>

using namespace std;

void displayVector(vector<int> &values)
{
    if (values.empty())
    {
        cout << "Vector is empty.\n";
        return;
    }

    cout << "Elements in vector: ";
    for (int value : values)
    {
        cout << value << " ";
    }
    cout << "\n";
}

int main()
{
    int n;

    //Validate number of elements
    while (true)
    {
        cout << "Enter number of elements: ";
        cin >> n;

        if (cin.fail() || n <= 0)
        {
            cin.clear();                    // reset error flag
            cin.ignore(10000, '\n');        // discard invalid input
            cout << "Invalid input. Enter a positive integer.\n";
        }
        else
        {
            break;
        }
    }

    vector<int> values(n);

    //Validate each element
    cout << "Enter " << n << " elements:\n";

    for (int i = 0; i < n; i++)
    {
        while (true)
        {
            cout << "Element " << i + 1 << ": ";
            cin >> values[i];

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Please enter an integer.\n";
            }
            else
            {
                break;
            }
        }
    }

    displayVector(values);

    return 0;
}