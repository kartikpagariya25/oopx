#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
using namespace std;

// Base Publication class
class Publication {
private:
    string title;
    string author;
    int publicationYear;
    double pricePerCopy;

    // Private validation functions
    bool isValidTitle(const string& t) const {
        if (t.empty() || t.length() > 100) {
            return false;
        }
        for (char c : t) {
            if (!isalnum(c) && c != ' ' && c != '-' && c != ':' && c != ',' 
                && c != '+' && c != '&' && c != '.' && c != '!' && c != '?') {
                return false;
            }
        }
        return true;
    }

    bool isValidAuthor(const string& a) const {
        if (a.empty() || a.length() > 100) {
            return false;
        }
        for (char c : a) {
            if (!isalpha(c) && c != ' ' && c != '-' && c != '.') {
                return false;
            }
        }
        return true;
    }

    bool isValidYear(int year) const {
        int currentYear = 2026;
        return year >= 1000 && year <= currentYear;
    }

    bool isValidPrice(double price) const {
        return price > 0 && price < 1000000;
    }

public:
    // Parameterized Constructor with validation
    Publication(const string& t, const string& a, int year, double price) {
        if (!isValidTitle(t)) {
            throw invalid_argument("Error: Title must be non-empty (max 100 chars) and contain valid characters!");
        }
        if (!isValidAuthor(a)) {
            throw invalid_argument("Error: Author must be non-empty (max 100 chars) and contain only letters, spaces, hyphens!");
        }
        if (!isValidYear(year)) {
            throw invalid_argument("Error: Publication year must be between 1000 and 2026!");
        }
        if (!isValidPrice(price)) {
            throw invalid_argument("Error: Price must be between 0 and 1000000!");
        }

        title = t;
        author = a;
        publicationYear = year;
        pricePerCopy = price;
    }

    // Getter functions
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getPublicationYear() const { return publicationYear; }
    double getPricePerCopy() const { return pricePerCopy; }

    // Display publication info
    void displayPublicationInfo() const {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Year: " << publicationYear << endl;
        cout << "Price per Copy: $" << fixed << setprecision(2) << pricePerCopy << endl;
    }
};

// Book class using composition with Publication
class Book {
private:
    Publication publication;
    int numberOfPages;
    int copiesOrdered;

    bool isValidPageCount(int pages) const {
        return pages > 0 && pages <= 10000;
    }

    bool isValidCopies(int copies) const {
        return copies > 0 && copies <= 1000000;
    }

public:
    // Parameterized Constructor with validation
    Book(const Publication& pub, int pages, int copies)
        : publication(pub) {
        if (!isValidPageCount(pages)) {
            throw invalid_argument("Error: Number of pages must be between 1 and 10000!");
        }
        if (!isValidCopies(copies)) {
            throw invalid_argument("Error: Copies ordered must be between 1 and 1000000!");
        }

        numberOfPages = pages;
        copiesOrdered = copies;
    }

    // Getter functions
    int getNumberOfPages() const { return numberOfPages; }
    int getCopiesOrdered() const { return copiesOrdered; }
    Publication getPublication() const { return publication; }

    // Calculate total sales for this book
    double calculateTotalSales() const {
        return copiesOrdered * publication.getPricePerCopy();
    }

    // Display book information
    void displayBookInfo() const {
        cout << "\n=== BOOK DETAILS ===" << endl;
        publication.displayPublicationInfo();
        cout << "Number of Pages: " << numberOfPages << endl;
        cout << "Copies Ordered: " << copiesOrdered << endl;
        cout << "Total Sales: $" << fixed << setprecision(2) << calculateTotalSales() << endl;
    }
};

// Magazine class using composition with Publication
class Magazine {
private:
    Publication publication;
    int issueNumber;
    int copiesOrdered;

    bool isValidIssueNumber(int issue) const {
        return issue > 0 && issue <= 1000;
    }

    bool isValidCopies(int copies) const {
        return copies > 0 && copies <= 1000000;
    }

public:
    // Parameterized Constructor with validation
    Magazine(const Publication& pub, int issue, int copies)
        : publication(pub) {
        if (!isValidIssueNumber(issue)) {
            throw invalid_argument("Error: Issue number must be between 1 and 1000!");
        }
        if (!isValidCopies(copies)) {
            throw invalid_argument("Error: Copies ordered must be between 1 and 1000000!");
        }

        issueNumber = issue;
        copiesOrdered = copies;
    }

    // Getter functions
    int getIssueNumber() const { return issueNumber; }
    int getCopiesOrdered() const { return copiesOrdered; }
    Publication getPublication() const { return publication; }

    // Calculate total sales for this magazine
    double calculateTotalSales() const {
        return copiesOrdered * publication.getPricePerCopy();
    }

    // Display magazine information
    void displayMagazineInfo() const {
        cout << "\n=== MAGAZINE DETAILS ===" << endl;
        publication.displayPublicationInfo();
        cout << "Issue Number: " << issueNumber << endl;
        cout << "Copies Ordered: " << copiesOrdered << endl;
        cout << "Total Sales: $" << fixed << setprecision(2) << calculateTotalSales() << endl;
    }
};

// Function to display all books and their copies
void displayAllBooksCopies(const vector<Book>& books) {
    cout << "\n\n========== BOOKS - COPIES ORDERED ==========" << endl;
    if (books.empty()) {
        cout << "No books available!" << endl;
        return;
    }

    cout << setw(30) << left << "Book Title" << setw(15) << "Author" << setw(12) << "Copies Ordered" << endl;
    cout << string(57, '-') << endl;

    for (const Book& book : books) {
        cout << setw(30) << left << book.getPublication().getTitle()
             << setw(15) << book.getPublication().getAuthor()
             << setw(12) << book.getCopiesOrdered() << endl;
    }
}

// Function to calculate and display total sales
void displayTotalSales(const vector<Book>& books, const vector<Magazine>& magazines) {
    cout << "\n========== TOTAL SALES SUMMARY ==========" << endl;

    double totalSalesBooks = 0;
    double totalSalesMagazines = 0;

    for (const Book& book : books) {
        totalSalesBooks += book.calculateTotalSales();
    }

    for (const Magazine& mag : magazines) {
        totalSalesMagazines += mag.calculateTotalSales();
    }

    double grandTotal = totalSalesBooks + totalSalesMagazines;

    cout << "Total Sales from Books: $" << fixed << setprecision(2) << totalSalesBooks << endl;
    cout << "Total Sales from Magazines: $" << fixed << setprecision(2) << totalSalesMagazines << endl;
    cout << "-----------------------------------" << endl;
    cout << "GRAND TOTAL SALES: $" << fixed << setprecision(2) << grandTotal << endl;
}

int main() {
    vector<Book> books;
    vector<Magazine> magazines;

    try {
        cout << "========== PUBLICATION MANAGEMENT SYSTEM ==========" << endl << endl;

        // Create Book 1
        cout << "Creating Book 1..." << endl;
        Publication pub1("The C++ Primer", "Stanley B. Lippman", 2013, 89.99);
        Book book1(pub1, 1000, 50);
        books.push_back(book1);
        cout << "Book 1 created successfully!" << endl;

        // Create Book 2
        cout << "\nCreating Book 2..." << endl;
        Publication pub2("Data Structures and Algorithms", "Robert Sedgewick", 2011, 75.50);
        Book book2(pub2, 800, 75);
        books.push_back(book2);
        cout << "Book 2 created successfully!" << endl;

        // Create Magazine 1
        cout << "\nCreating Magazine 1..." << endl;
        Publication pub3("Scientific American", "Various Authors", 2026, 12.99);
        Magazine magazine1(pub3, 5, 200);
        magazines.push_back(magazine1);
        cout << "Magazine 1 created successfully!" << endl;

        // Create Magazine 2
        cout << "\nCreating Magazine 2..." << endl;
        Publication pub4("National Geographic", "Various Authors", 2026, 14.99);
        Magazine magazine2(pub4, 3, 150);
        magazines.push_back(magazine2);
        cout << "Magazine 2 created successfully!" << endl;

        // Display all book details
        cout << "\n\n========== DETAILED INFORMATION ==========" << endl;
        for (int i = 0; i < books.size(); i++) {
            cout << "\nBook " << (i + 1) << ":";
            books[i].displayBookInfo();
        }

        for (int i = 0; i < magazines.size(); i++) {
            cout << "\nMagazine " << (i + 1) << ":";
            magazines[i].displayMagazineInfo();
        }

        // Display all books with copies ordered
        displayAllBooksCopies(books);

        // Display total sales
        displayTotalSales(books, magazines);

        cout << "\n=================================================" << endl;

    } catch (const invalid_argument& e) {
        cerr << "\n" << e.what() << endl;
        return 1;
    } catch (const exception& e) {
        cerr << "\nUnexpected error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
