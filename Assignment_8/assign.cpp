#include <iostream>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

    
bool containsAlphabet(const string &str)
{
    for(char c : str)
        if(isalpha(c))
            return true;
    return false;
}

string getValidString(const string &msg)
{
    string input;

    while(true)
    {
        cout << msg;
        getline(cin,input);

        if(!input.empty() && containsAlphabet(input))
            return input;

        cout << "Invalid input. Text must contain alphabet characters.\n";
    }
}

int getValidInt(const string &msg,int minVal,int maxVal)
{
    string input;
    int value;

    while(true)
    {
        cout << msg;
        getline(cin,input);

        stringstream ss(input);

        if(ss >> value && ss.eof() && value>=minVal && value<=maxVal)
            return value;

        cout << "Invalid input. Enter number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

float getValidFloat(const string &msg)
{
    string input;
    float value;

    while(true)
    {
        cout << msg;
        getline(cin,input);

        stringstream ss(input);

        if(ss >> value && ss.eof() && value>0)
            return value;

        cout << "Invalid input. Enter a valid positive number.\n";
    }
}

/* ---------- PUBLICATION CLASS ---------- */

class Publication
{
private:
    string title;
    float price;
    int copies;

    static float totalSales;

public:

    void inputPublication()
    {
        title = getValidString("Enter Title: ");
        price = getValidFloat("Enter Price: ");
        copies = getValidInt("Enter Copies Sold: ",0,100000);
    }

    void saleCopy()
    {
        totalSales += price * copies;
    }

    static void showTotalSales()
    {
        cout << "\nTotal Sales of All Publications = "
             << totalSales << endl;
    }
};

float Publication::totalSales = 0;

/* ---------- BOOK CLASS ---------- */

class Book
{
private:
    Publication pub;   // Composition
    string author;
    int orderedCopies;

public:

    void orderCopies()
    {
        cout << "\nEnter Book Details\n";

        pub.inputPublication();

        author = getValidString("Enter Author Name: ");

        orderedCopies = getValidInt("Enter Copies Ordered: ",0,100000);

        pub.saleCopy();
    }

    int getOrderedCopies()
    {
        return orderedCopies;
    }
};

/* ---------- MAGAZINE CLASS ---------- */

class Magazine
{
private:
    Publication pub;   // Composition
    int orderQuantity;
    string issue;

public:

    void orderQty()
    {
        cout << "\nEnter Magazine Details\n";

        pub.inputPublication();

        orderQuantity = getValidInt("Enter Order Quantity: ",0,100000);

        issue = getValidString("Enter Current Issue: ");

        pub.saleCopy();
    }

    void receiveIssue()
    {
        cout << "Issue Received: " << issue << endl;
    }
};

/* ---------- MAIN PROGRAM ---------- */

int main()
{
    int nBooks,nMags;

    nBooks = getValidInt("Enter number of Books (1-50): ",1,50);

    Book *books = new Book[nBooks];

    for(int i=0;i<nBooks;i++)
    {
        cout << "\nBook " << i+1 << endl;
        books[i].orderCopies();
    }

    nMags = getValidInt("\nEnter number of Magazines (1-50): ",1,50);

    Magazine *mags = new Magazine[nMags];

    for(int i=0;i<nMags;i++)
    {
        cout << "\nMagazine " << i+1 << endl;
        mags[i].orderQty();
        mags[i].receiveIssue();
    }

    cout << "\nCopies Ordered for Each Book\n";

    for(int i=0;i<nBooks;i++)
    {
        cout << "Book " << i+1
             << " : " << books[i].getOrderedCopies() << endl;
    }

    Publication::showTotalSales();

    delete[] books;
    delete[] mags;

    return 0;
}