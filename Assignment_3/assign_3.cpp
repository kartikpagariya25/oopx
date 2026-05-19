//kartik pagariya roll-32

/*Design and implement a C++ program to model a banking system where the class 
BankAccount keeps track of the total number of accounts created and the total 
balance across all accounts. Use static data members to maintain these values and 
static member functions to retrieve and display them. Additionally, implement a 
member function in the BankAccount class that takes another BankAccount object as 
an argument and displays the two account balances in ascending order.*/

/*instrcution:-  take objecta as parameter for arranging in asceding or descnding the balance*/

#include<iostream>
#include<limits>

using namespace std;


class BankAccount
{
    private:
    double balance;
    static int totalaccounts;  //count kro how many BankAccount objects created.
    static int totalbalance;

    public:
    BankAccount(double initbalance)
    {
        while(initbalance<0) //jar initial balance less than 0 asla tr apan invalid aahe as dakhvt
        {
            cout<<"invalid balance. Blance cant be less than 0;"<<endl;
            cout<<"Enter valid balance: ";
            cin>>initbalance;

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                initbalance=-1;
            }
        }
        balance += initbalance;
        totalaccounts++;
        totalbalance+=balance;
    }

    double getbalance() const
    {
        return balance;
    }

    static void displaytotalaccounts()
    {
        cout<<"Total accounts: "<<totalaccounts<<endl;
    }
    static void displaytotalbalance()
    {
        cout<<"total balance: "<<totalbalance<<endl;
    }

    void displayfinalbalance(BankAccount &a) 
    {
        if(balance<=a.balance)
        {
            cout<<balance<<" "<<a.balance<<endl;
        }
        else{
            cout<<a.balance<<" "<<balance<<endl;
        }
    }
    
};


int BankAccount::totalaccounts=0;
int BankAccount::totalbalance=0.0;

int main()
{
    double bal1, bal2;

    cout<<"Enter balance for account 1: ";
    cin>>bal1;
    while(cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout<<"Invalid input. Enter a valid balance: "<<endl;
        cin>>bal1;
    }

    cout<<"Enter the balance for account 2: ";
    cin>>bal2;
    while(cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout<<"Invalid input. Enter a valid balance: "<<endl;
        cin>>bal2;
    }

    BankAccount acc1(bal1);
    BankAccount acc2(bal2);

    cout<<"Balance in assending order: \n";
    acc1.displayfinalbalance(acc2);

    cout<<endl;

    BankAccount::displaytotalaccounts();
    BankAccount::displaytotalbalance();
    return 0;    
}



// int main()
// {
//     int x;
//     cin>>x;
//     if(cin.fail())
//     {
//         cin.clear();
//         cin.ignore(numeric_limits<streamsize>::max(),'\n');
//         cout<<"Invalid input"<<endl;
//     }

//     return 0;
// }