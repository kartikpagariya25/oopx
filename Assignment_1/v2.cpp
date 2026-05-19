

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

    // Ye helper function long strings ko next line me print karta hai
    // bina truncate kiye, aur columns ka alignment maintain karta hai
    void printWrappedRow() {

        const int ID_W = 10;
        const int NAME_W = 25;
        const int AUTH_W = 20;
        const int PRICE_W = 12;

        size_t namePos = 0, authPos = 0;
        bool firstLine = true;

        // Jab tak bookname ya author ka text bacha ho
        while (namePos < bookname.length() || authPos < author.length()) {

            // Book ID sirf first line me print hoga
            if (firstLine)
                cout << setw(ID_W) << bookid;
            else
                cout << setw(ID_W) << " ";

            // Book name ka next part print hoga
            cout << setw(NAME_W)
                 << bookname.substr(namePos, NAME_W);

            // Author ka next part print hoga
            cout << setw(AUTH_W)
                 << author.substr(authPos, AUTH_W);

            // Price sirf first line me print hoga
            if (firstLine)
                cout << setw(PRICE_W) << fixed << setprecision(2) << price;
            else
                cout << setw(PRICE_W) << " ";

            cout << endl;

            // Next chunk ke liye position update
            namePos += NAME_W;
            authPos += AUTH_W;
            firstLine = false;
        }
    }

public:
    void getDetails() {

        // Book ID validation
        while (true) {
            cout << "Enter Book ID (greater than 0): ";
            cin >> bookid;

            if (cin.fail()) {
                cout << "Error: Book ID must be a number.\n";
            }
            else if (bookid <= 0) {
                cout << "Error: Book ID must be greater than zero.\n";
            }
            else {
                cin.ignore(1000, '\n'); // newline clear
                break;
            }

            cin.clear();
            cin.ignore(1000, '\n');
        }

        // Book Name input
        while (true) {
            cout << "Enter Book Name: ";
            getline(cin, bookname);

            if (bookname.empty())
                cout << "Error: Book name cannot be empty.\n";
            else
                break;
        }

        // Author Name input
        while (true) {
            cout << "Enter Author Name: ";
            getline(cin, author);

            if (author.empty())
                cout << "Error: Author name cannot be empty.\n";
            else
                break;
        }

        // Price validation
        while (true) {
            cout << "Enter Price (greater than 0): ";
            cin >> price;

            if (cin.fail()) {
                cout << "Error: Price must be numeric.\n";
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

    // Sirf wrapper call karta hai
    void printDetails() {
        printWrappedRow();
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

    // Object array
    Book books[n];

    // Input details
    for (int i = 0; i < n; i++) {
        cout << "\nBook " << i + 1 << " details:\n";
        books[i].getDetails();
    }

    // Table header
    cout << "\nBook Information:\n";
    cout << setw(10) << "Book ID"
         << setw(25) << "Book Name"
         << setw(20) << "Author"
         << setw(12) << "Price" << endl;
    cout << string(67, '-') << endl;

    // Print details and calculate total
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
