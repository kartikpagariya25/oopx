#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <iomanip>
#include <vector>
#include <cmath>
using namespace std;

// -------- VALIDATION FUNCTIONS --------

bool isValidString(const string& s, bool allowSpaces = true) {
    if (s.empty() || s.length() > 100) {
        return false;
    }
    for (char c : s) {
        if (!isalpha(c) && (allowSpaces && c != ' ' && c != '-')) {
            return false;
        }
    }
    return true;
}

bool isValidPrice(double price) {
    return price > 0 && price <= 100000 && isfinite(price);
}

bool isValidPages(int pages) {
    return pages > 0 && pages <= 50000;
}

bool isValidISBN(const string& isbn) {
    if (isbn.empty() || isbn.length() > 20) {
        return false;
    }
    for (char c : isbn) {
        if (!isdigit(c) && c != '-') {
            return false;
        }
    }
    return true;
}

// -------- BOOK CLASS --------

class Book {
private:
    int bookId;
    string title;
    string author;
    string isbn;
    int pages;
    double price;
    static int bookCount;

public:
    // Constructor - Parameterized with validation
    Book(int id, const string& t, const string& a, const string& i, int p, double pr) {
        if (!isValidString(t)) {
            throw invalid_argument("Invalid title! Must contain only letters and spaces.");
        }
        if (!isValidString(a)) {
            throw invalid_argument("Invalid author name! Must contain only letters and spaces.");
        }
        if (!isValidISBN(i)) {
            throw invalid_argument("Invalid ISBN! Must contain only digits and hyphens.");
        }
        if (!isValidPages(p)) {
            throw invalid_argument("Invalid pages! Must be between 1 and 50000.");
        }
        if (!isValidPrice(pr)) {
            throw invalid_argument("Invalid price! Must be between 0 and 100000.");
        }

        bookId = id;
        title = t;
        author = a;
        isbn = i;
        pages = p;
        price = pr;
        bookCount++;

        cout << fixed << setprecision(2);
        cout << "✓ Book Constructor Called: Object created at address " << this << endl;
        cout << "  Book #" << bookCount << " - \"" << title << "\" by " << author << endl;
    }

    // Copy Constructor
    Book(const Book& other) {
        bookId = other.bookId;
        title = other.title;
        author = other.author;
        isbn = other.isbn;
        pages = other.pages;
        price = other.price;
        bookCount++;

        cout << "✓ Copy Constructor Called for: " << title << endl;
    }

    // Destructor
    ~Book() {
        cout << "✗ Book Destructor Called: Object at address " << this 
             << " destroyed" << endl;
        cout << "  \"" << title << "\" has been deleted from memory" << endl;
        bookCount--;
    }

    // Display book details
    void displayDetails() const {
        cout << fixed << setprecision(2);
        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(20) << "Book ID" << ": " << bookId << endl;
        cout << left << setw(20) << "Title" << ": " << title << endl;
        cout << left << setw(20) << "Author" << ": " << author << endl;
        cout << left << setw(20) << "ISBN" << ": " << isbn << endl;
        cout << left << setw(20) << "Pages" << ": " << pages << endl;
        cout << left << setw(20) << "Price" << ": $" << price << endl;
        cout << left << setw(20) << "Memory Address" << ": " << this << endl;
        cout << "---------------------------------------------------------------\n";
    }

    // Getters
    int getBookId() const { return bookId; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getISBN() const { return isbn; }
    int getPages() const { return pages; }
    double getPrice() const { return price; }

    static int getBookCount() { return bookCount; }
};

// Initialize static member
int Book::bookCount = 0;

// -------- DISPLAY FUNCTIONS --------

void displaySeparator() {
    cout << "\n" << string(70, '=') << endl;
}

void displaySubtitle(const string& title) {
    cout << "\n" << title << endl;
    cout << string(70, '-') << endl;
}


// -------- MAIN PROGRAM --------

int main() {
    vector<Book*> books;
    int choice;

    displaySeparator();
    cout << "BOOK MANAGEMENT SYSTEM - DYNAMIC MEMORY ALLOCATION" << endl;
    displaySeparator();

    while (true) {
        cout << "\n📚 MENU:\n";
        cout << "1. Add a New Book (Using new keyword)\n";
        cout << "2. Display All Books\n";
        cout << "3. Display Book Count and Memory Info\n";
        cout << "4. Create Book Copy (Demonstrate Copy Constructor)\n";
        cout << "5. Delete All Books (Manual cleanup with delete)\n";
        cout << "6. Exit\n\n";

        cout << "Enter your choice (1-6): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "✗ Invalid input! Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            switch (choice) {
                case 1: {
                    // Add a new book using dynamic memory allocation
                    displaySubtitle("ADD A NEW BOOK");

                    int bookId, pages;
                    string title, author, isbn;
                    double price;

                    // Input Book ID
                    while (true) {
                        cout << "Enter Book ID: ";
                        cin >> bookId;
                        if (cin.fail() || bookId <= 0) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cerr << "✗ Error: Book ID must be a positive number!\n";
                        } else {
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            break;
                        }
                    }

                    // Input Title
                    while (true) {
                        cout << "Enter Book Title: ";
                        getline(cin, title);
                        if (!isValidString(title)) {
                            cerr << "✗ Error: Title must contain only letters and spaces!\n";
                        } else {
                            break;
                        }
                    }

                    // Input Author
                    while (true) {
                        cout << "Enter Author Name: ";
                        getline(cin, author);
                        if (!isValidString(author)) {
                            cerr << "✗ Error: Author must contain only letters and spaces!\n";
                        } else {
                            break;
                        }
                    }

                    // Input ISBN
                    while (true) {
                        cout << "Enter ISBN (digits and hyphens): ";
                        getline(cin, isbn);
                        if (!isValidISBN(isbn)) {
                            cerr << "✗ Error: ISBN must contain only digits and hyphens!\n";
                        } else {
                            break;
                        }
                    }

                    // Input Pages
                    while (true) {
                        cout << "Enter Number of Pages: ";
                        cin >> pages;
                        if (cin.fail() || !isValidPages(pages)) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cerr << "✗ Error: Pages must be between 1 and 50000!\n";
                        } else {
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            break;
                        }
                    }

                    // Input Price
                    while (true) {
                        cout << "Enter Price ($): ";
                        cin >> price;
                        if (cin.fail() || !isValidPrice(price)) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cerr << "✗ Error: Price must be between 0 and 100000!\n";
                        } else {
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            break;
                        }
                    }

                    // Dynamically allocate memory for new Book object
                    cout << "\n⚙️  Allocating memory with 'new' keyword...\n";
                    Book* newBook = new Book(bookId, title, author, isbn, pages, price);
                    books.push_back(newBook);

                    cout << "\n✓ Book added successfully!\n";
                    break;
                }

                case 2: {
                    // Display all books
                    displaySubtitle("ALL BOOKS IN SYSTEM");

                    if (books.empty()) {
                        cout << "No books in the system yet.\n";
                    } else {
                        cout << fixed << setprecision(2);
                        cout << left << setw(5) << "No."
                             << setw(15) << "Title"
                             << setw(15) << "Author"
                             << setw(12) << "Pages"
                             << setw(10) << "Price"
                             << setw(20) << "Memory Address" << endl;
                        cout << string(77, '-') << endl;

                        for (size_t i = 0; i < books.size(); i++) {
                            cout << left << setw(5) << (i + 1)
                                 << setw(15) << books[i]->getTitle().substr(0, 14)
                                 << setw(15) << books[i]->getAuthor().substr(0, 14)
                                 << setw(12) << books[i]->getPages()
                                 << setw(10) << "$" << books[i]->getPrice()
                                 << setw(20) << books[i] << endl;
                        }

                        cout << "\nDetailed view of each book:\n";
                        for (size_t i = 0; i < books.size(); i++) {
                            cout << "\nBook #" << (i + 1) << ":";
                            books[i]->displayDetails();
                        }
                    }
                    break;
                }

                case 3: {
                    // Display memory information
                    displaySubtitle("MEMORY INFORMATION & STATISTICS");

                    cout << fixed << setprecision(2);
                    cout << "Total Books Created: " << Book::getBookCount() << endl;
                    cout << "Books Currently in Memory: " << books.size() << endl;
                    cout << "Size of each Book object: " << sizeof(Book) << " bytes\n";
                    cout << "Total memory used by books: " 
                         << (books.size() * sizeof(Book)) << " bytes\n\n";

                    if (!books.empty()) {
                        cout << "Memory addresses of all books:\n";
                        for (size_t i = 0; i < books.size(); i++) {
                            cout << "  Book #" << (i + 1) << " (" << books[i]->getTitle() 
                                 << ") at address: " << books[i] << endl;
                        }
                    }
                    break;
                }

                case 4: {
                    // Demonstrate copy constructor
                    displaySubtitle("COPY CONSTRUCTOR DEMONSTRATION");

                    if (books.empty()) {
                        cout << "No books available to copy.\n";
                    } else {
                        cout << "Available books:\n";
                        for (size_t i = 0; i < books.size(); i++) {
                            cout << "  " << (i + 1) << ". " << books[i]->getTitle() << endl;
                        }

                        int bookNum;
                        cout << "\nEnter book number to copy (1-" << books.size() << "): ";
                        cin >> bookNum;
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        if (bookNum < 1 || bookNum > (int)books.size()) {
                            cerr << "✗ Invalid selection!\n";
                        } else {
                            cout << "\n⚙️  Creating copy of book using copy constructor...\n";
                            Book* copiedBook = new Book(*books[bookNum - 1]);
                            books.push_back(copiedBook);
                            cout << "✓ Book copied successfully!\n";
                        }
                    }
                    break;
                }

                case 5: {
                    // Delete all books manually
                    displaySubtitle("MANUAL CLEANUP - DELETING ALL BOOKS");

                    if (books.empty()) {
                        cout << "No books to delete.\n";
                    } else {
                        cout << "⚙️  Deallocating memory with 'delete' keyword...\n";
                        cout << "Deleting " << books.size() << " book(s)...\n\n";

                        for (size_t i = 0; i < books.size(); i++) {
                            delete books[i];
                        }

                        books.clear();
                        cout << "\n✓ All books deleted successfully!\n";
                        cout << "Memory has been freed.\n";
                    }
                    break;
                }

                case 6: {
                    // Exit program
                    displaySubtitle("PROGRAM EXIT");

                    if (!books.empty()) {
                        cout << "Cleaning up remaining books before exit...\n";
                        for (size_t i = 0; i < books.size(); i++) {
                            delete books[i];
                        }
                        books.clear();
                    }

                    cout << "\nThank you for using Book Management System!\n";
                    cout << "Program terminated gracefully.\n";
                    displaySeparator();
                    return 0;
                }

                default: {
                    cerr << "✗ Invalid choice! Please select 1-6.\n";
                }
            }

        } catch (const invalid_argument& e) {
            cerr << "✗ Validation Error: " << e.what() << endl;
        } catch (const exception& e) {
            cerr << "✗ Unexpected Error: " << e.what() << endl;
        }
    }

    return 0;
}







