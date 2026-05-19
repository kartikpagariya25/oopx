#include <iostream>
#include <iomanip>

using namespace std;

int main()
{
    // Student details
    string name = "kartik";
    int rollNo = 21;
    int sub1 = 100;
    int sub2 = 85;
    int sub3 = 90;

    // Calculations
    int total = sub1 + sub2 + sub3;
    double average = total / 3.0;

    // Table header
    cout << "-------------------------------------------------------------------------" << endl;
    cout << setw(10) << "Name"
         << setw(10) << "Roll No"
         << setw(8)  << "OOP"
         << setw(8)  << "CN"
         << setw(8)  << "DBMS"
         << setw(10) << "Total"
         << setw(10) << "Average" << endl;
    cout << "--------------------------------------------------------------------------" << endl;

    // Table data
    cout << setw(10) << name
         << setw(10) << rollNo
         << setw(8)  << sub1
         << setw(8)  << sub2
         << setw(8)  << sub3
         << setw(10) << total
         << setw(10) << fixed << setprecision(2) << average << endl;

    cout << "---------------------------------------------------------------------------" << endl;

    return 0;
}
