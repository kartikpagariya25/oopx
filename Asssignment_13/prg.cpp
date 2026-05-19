// Kartik Rajesh Pagariya    roll no: 32        PRN:12520029

// Write a C++ program that implements a generic function template
// to sort an array of any data type using bubble sort algorithm.
// Program should accept an array of int type and its size from user,
// then sort it and display the sorted array.

#include <iostream>
#include <limits>
using namespace std;

template <typename T>
void bubbleSort(T arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                T temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }

        // Stop early when array becomes sorted.
        if (!swapped)
        {
            break;
        }
    }
}

int readValidatedInt(const char* prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            return value;
        }

        cout << "Invalid input. Please enter an integer value.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main()
{
    int n;

    while (true)
    {
        n = readValidatedInt("Enter size of array (1 to 1000): ");
        if (n >= 1 && n <= 1000)
        {
            break;
        }
        cout << "Invalid size. Please enter a value between 1 and 1000.\n";
    }

    int* arr = new int[n];

    cout << "Enter " << n << " integer element(s):\n";
    for (int i = 0; i < n; i++)
    {
        while (true)
        {
            cout << "Element " << i + 1 << ": ";
            if (cin >> arr[i])
            {
                break;
            }

            cout << "Invalid input. Please enter an integer value.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    bubbleSort(arr, n);

    cout << "Sorted array: ";
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << ' ';
    }
    cout << '\n';

    delete[] arr;
    return 0;
}
// Kartik Rajesh Pagariya    roll no: 32        PRN:12520029


//write a c++ prg that implements a generic function template to sort array of any data type using bubble sort algorithm.
//program should accept an array of int type and its size from user and then sort it and display the sorted array.


