/*Assignment 1
Write a c++ program to implement class name BOOK with the following
data members : bookid,bookname,author,price.
Function: getDetails();  printDetails(); getPrice()
The program should accept the multiple books details and display it using tabular form; calculate and display the total price.
*/


// agar datatype check karna ho toh "typeid()" bhi use kar sakte. But ye ek run time pr kaam karenga, compile time pr nahi.
//aur ek method ye bhi hai ki hum "cin.fail()" use kar sakte hain input validation ke liye.(compile time pr kaam karega)
// constexpr() nahi use karo bcoz hum user input le rahe hain jo ki runtime pr hota hai.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Book {
private:
    int bookid;
    string bookname;
    string author;
    double price;

public:
    void getDetails() {

        // Book ID validation
        while (true) {
            cout << "Enter Book ID (greater than 0): ";
            cin >> bookid;

            if (cin.fail()) {   // constexpr() nahi use karo bcoz hum user input le rahe hain jo ki runtime pr hota hai.      
                cout << "Error: Book ID must be a number.\n";
            } 
            else if (bookid <= 0) {
                cout << "Error: Book ID must be greater than zero.\n";
            } 
            else {
                cin.ignore(1000, '\n');
                break;
            }

            cin.clear();
            cin.ignore(1000, '\n');
        }

        // Book Name validation
        while (true) {
            cout << "Enter Book Name: ";
            getline(cin, bookname);

            if (bookname.empty()) {
                cout << "Error: Book name cannot be empty.\n";
            } 
            else {
                break;
            }
        }

        // Author Name validation
        while (true) {
            cout << "Enter Author Name: ";
            getline(cin, author);

            if (author.empty()) {
                cout << "Error: Author name cannot be empty.\n";
            } 
            else {
                break;
            }
        }

        // Price validation
        while (true) {
            cout << "Enter Price (greater than 0): ";
            cin >> price;

            if (cin.fail()) {
                cout << "Error: Price must be a number.\n";
            } 
            else if (price <= 0) {
                cout << "Error: Price must be greater than zero.\n";
            } 
            else {
                break;
            }

            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    void printDetails() {
        cout << setw(10) << bookid
             << setw(25) << bookname
             << setw(20) << author
             << setw(12) << fixed << setprecision(2) << price << endl;
              // fixed ka matlab yani 1.2345+02 = 123.45 and set precision(2) means 2 decimal places
    }

    double getBill() {
        return price;
    }
};

int main() {
    int n;

    // Number of books validation
    while (true) {
        cout << "Enter number of books (greater than 0): ";
        cin >> n;

        if (cin.fail()) {
            cout << "Error: Number of books must be numeric.\n";
        } 
        else if (n <= 0) {
            cout << "Error: Number of books must be greater than zero.\n";
        } 
        else {
            break;
        }

        cin.clear();
        cin.ignore(1000, '\n');
    }

    Book books[n];

    for (int i = 0; i < n; i++) {
        cout << "\nBook " << i + 1 << " details:\n";
        books[i].getDetails();
    }

    cout << "\nBook Information:\n";
    cout << setw(10) << "Book ID"
         << setw(25) << "Book Name"
         << setw(20) << "Author"
         << setw(12) << "Price" << endl;
    cout << string(67, '-') << endl;

    double totalBill = 0;
    for (int i = 0; i < n; i++) {
        books[i].printDetails();
        totalBill += books[i].getBill();
    }

    cout << string(67, '-') << endl;
    cout << setw(55) << "Total Bill:"
         << setw(12) << fixed << setprecision(2) << totalBill << endl;

    return 0;
}
