//Kartik pagariya roll-32

/*Write a C++ program to implement a class Book with suitable data members. Use 
constructors to initialize book details and a destructor to indicate object destruction, 
thereby demonstrating the concepts of objects, classes, constructors, and destructors.*/


#include <iostream>
#include <string>
#include <limits> //numeric limits ka inbuilt header file
#include <cctype> //isalpha ka inbuilt header file
#include <iomanip> // set width 
using namespace std;


bool isalphabet(string &s) {   //&s se sirf ek copy create hogi, real string ko modify nahi karega.
    if (s.empty()) return false;

    for (char c : s) {
        if (!isalpha(c) && c != ' ')
            return false;
    }
    return true;
}

class Book {
    int bookid;
    string title;
    string author;
    int pages;
    float price;
    int objectno;

    static int usedids[100]; //static variables are shared among all instances of the class. There's only one copy of usedids and usedcount in memory, irrespective hum kitne bhi objects banayein.
    static int usedcount; //Each Book object has its own bookid. But we need to ensure no two books have the same ID across AL objects.

public:
    Book(int objno) {
        objectno = objno;

        cout << "Constructor called for Book object " << objectno
             << " at address " << this << endl;

        
        while (true) {
            cout << "Enter book ID: ";
            cin >> bookid;

            if (cin.fail() || bookid <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Book ID must be positive.\n";
                continue;
            }

            bool duplicate = false;
            for (int i = 0; i < usedcount; i++) {
                if (usedids[i] == bookid) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "Invalid input. Book ID already exists.\n";
            } else {
                usedids[usedcount++] = bookid;
                break;
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        
        while (true) {
            cout << "Enter book title: ";
            getline(cin, title);

            if (isalphabet(title))
                break;

            cout << "Invalid input. Title must contain only alphabets and spaces.\n";
        }

        while (true) {
            cout << "Enter author name: ";
            getline(cin, author);

            if (isalphabet(author))
                break;

            cout << "Invalid input. Author name must contain only alphabets and spaces.\n";
        }

        
        while (true) {
            cout << "Enter number of pages: ";
            cin >> pages;

            if (cin.fail() || pages <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Enter a positive integer.\n";
            } else {
                break;
            }
        }

        
        while (true) {
            cout << "Enter book price: ";
            cin >> price;

            if (cin.fail() || price <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Enter a positive price.\n";
            } else {
                break;
            }
        }
    }

    void display() const {
        cout << left
             << setw(8)  << bookid
             << setw(25) << title
             << setw(25) << author
             << setw(10) << pages
             << setw(10) << price
             << endl;
    }

    ~Book() {
        cout << "Destructor called for Book object " << objectno
             << " at address " << this << endl;    // this ek implicit pointer hai jo current object ke address ko point karta hai
    }
};

int Book::usedids[100];
int Book::usedcount = 0;

int main() {
    int n;

    while (true) {
        cout << "Enter number of books: ";
        cin >> n;

        if (cin.fail() || n <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a positive integer.\n";
        } else {
            break;
        }
    }
    //Book* → Pointer to ONE Book object   //Book*[n]→ Array of n pointers to Book  //Book**→ Pointer to the first element of that array
    Book **library = new Book*[n];   //idhar dynamic memory allocation bcoz kitne n number of books hai ye runtime pr decide hoga

    for (int i = 0; i < n; i++) {
        cout << "\nBook " << i + 1 << endl;
        library[i] = new Book(i + 1); // Constructor runs here for each bok, creating a new book obj.
    }

    cout << "\nBook List:\n";
    cout << left
         << setw(8)  << "ID"
         << setw(25) << "Title"
         << setw(25) << "Author"
         << setw(10) << "Pages"
         << setw(10) << "Price"
         << endl;

    for (int i = 0; i < n; i++) {
        library[i]->display();  //library[i] is a pointer to a Book object, so we use -> to call the display() method on that object.
    }

    for (int i = n - 1; i >= 0; i--) {   //idhar destructors ko reverse order me call kiya, kyunki last me jo book create hui hai uska destructor pehle call hona chahiye.
        delete library[i];
    }

    delete[] library;

    return 0;
}
