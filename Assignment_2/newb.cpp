#include <iostream>
#include <string>
#include <limits>//numerics limits use krne ke liye
#include <cctype>// isalpha method use krne ke liye

using namespace std;


bool isalphabet(const string &s) {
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

public:
    Book(int existingIDs[], int &idCount) {

        while (true) {
            cout << "Enter Book ID: ";
            cin >> bookid;

            if (cin.fail() || bookid <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. ID must be positive integer.\n";
                continue;
            }

            bool duplicate = false;
            for (int i = 0; i < idCount; i++) {
                if (existingIDs[i] == bookid) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "Invalid input. Book ID already exists.\n";
            } else {
                existingIDs[idCount++] = bookid;
                break;
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        
        while (true) {
            cout << "Enter Title: ";
            getline(cin, title);

            if (isalphabet(title))
                break;

            cout << "Invalid input. Title must contain only alphabets and spaces.\n";
        }

        while (true) {
            cout << "Enter Author: ";
            getline(cin, author);

            if (isalphabet(author))
                break;

            cout << "Invalid input. Author must contain only alphabets and spaces.\n";
        }

        while (true) {
            cout << "Enter Number of Pages: ";
            cin >> pages;

            if (cin.fail() || pages <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Pages must be positive integer.\n";
            } else {
                break;
            }
        }

        while (true) {
            cout << "Enter Price: ";
            cin >> price;

            if (cin.fail() || price <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Price must be positive number.\n";
            } else {
                break;
            }
        }

        cout << "Constructor executed for Book ID: " << bookid << endl;
    }

    void display() const {
        cout << "\nBook Details\n";
        cout << "ID: " << bookid << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Pages: " << pages << endl;
        cout << "Price: " << price << endl;
    }

    ~Book() {
        cout << "Destructor executed for Book ID: " << bookid << endl;
    }
};

int main() {

    int n;

    while (true) {
        cout << "Enter total number of books: ";
        cin >> n;

        if (cin.fail() || n <= 0 || n > 100) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter integer between 1 and 100.\n";
        } else {
            break;
        }
    }

    int existingIDs[100];
    int idCount = 0;

    Book* books[100];

    for (int i = 0; i < n; i++) {
        cout << "\nEntering details for Book " << i + 1 << endl;
        books[i] = new Book(existingIDs, idCount);
    }

    cout << "\nDisplaying All Books\n";

    for (int i = 0; i < n; i++) {
        books[i]->display();
    }

    for (int i = 0; i < n; i++) {
        delete books[i];
    }

    return 0;
}