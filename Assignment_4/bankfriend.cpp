//friend class assignment.

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

class manager;
class customer;
void audit_account(class account &acc);

class account
{
private:
    int account_number;
    string holder_name;
    double balance;
    int pin;
    bool locked;

    static int next_account_number;
    static const double minimum_balance;

    account(string name, double initial_balance, int user_pin)
    {
        account_number = next_account_number++;
        holder_name = name;
        balance = initial_balance;
        pin = user_pin;
        locked = false;
    }

    friend class manager;
    friend class customer;
    friend void audit_account(account &acc);
};

int account::next_account_number = 1001;
const double account::minimum_balance = 1000.0;

class manager
{
private:
    vector<account> &accounts;
    string manager_id = "admin";
    string manager_password = "admin123";

    void clear_input()
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    bool validate_name(string name)
    {
        if (name.length() < 3 || name.length() > 50)
            return false;

        for (char c : name)
            if (!isalpha(c) && c != ' ')
                return false;

        return true;
    }

    bool validate_pin(int user_pin)
    {
        return (user_pin >= 1000 && user_pin <= 9999);
    }

public:
    manager(vector<account> &acc) : accounts(acc) {}
    bool login()
    {
        string id, pass;

        cout << "Enter Manager ID: ";
        cin >> id;
        cout << "Enter Password: ";
        cin >> pass;

        return (id == manager_id && pass == manager_password);
    }
    void create_account()
    {
        string name;
        double initial_balance;
        int user_pin;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        while (true)
        {
            cout << "Enter holder name: ";
            getline(cin, name);

            if (validate_name(name))
                break;

            cout << "Invalid name. Try again.\n";
        }
        while (true)
        {
            cout << "Enter initial balance: ";
            cin >> initial_balance;

            if (!cin.fail() && initial_balance >= account::minimum_balance)
                break;

            cout << "Invalid balance. Minimum required: "
                 << account::minimum_balance << endl;
            clear_input();
        }
        while (true)
        {
            cout << "Set 4-digit PIN: ";
            cin >> user_pin;

            if (!cin.fail() && validate_pin(user_pin))
                break;

            cout << "Invalid PIN. Try again.\n";
            clear_input();
        }
        account new_account(name, initial_balance, user_pin);
        accounts.push_back(new_account);

        cout << "Account created successfully.\n";
        cout << "Account Number: "
             << accounts.back().account_number << endl;
    }

    void list_all_accounts()
    {
        if (accounts.empty())
        {
            cout << "No accounts available.\n";
            return;
        }

        for (auto &acc : accounts)
        {
            cout << "Account Number: "
                 << acc.account_number
                 << " | Name: "
                 << acc.holder_name
                 << " | Status: "
                 << (acc.locked ? "Locked" : "Active")
                 << endl;
        }
    }

    void audit()
    {
        int acc_no;

        while (true)
        {
            cout << "Enter account number: ";
            cin >> acc_no;

            if (!cin.fail())
                break;

            cout << "Invalid input. Try again.\n";
            clear_input();
        }

        for (auto &acc : accounts)
        {
            if (acc.account_number == acc_no)
            {
                audit_account(acc);
                return;
            }
        }

        cout << "Account not found.\n";
    }
};

class customer
{
private:
    vector<account> &accounts;
    int logged_in_index = -1;

    void clear_input()
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    bool verify_pin(account &acc)
    {
        int entered_pin;
        int attempts = 3;

        while (attempts--)
        {
            cout << "Enter PIN: ";
            cin >> entered_pin;

            if (cin.fail())
            {
                clear_input();
                continue;
            }

            if (entered_pin == acc.pin)
                return true;

            cout << "Incorrect PIN. Attempts left: "
                 << attempts << endl;
        }

        acc.locked = true;
        cout << "Account locked due to multiple failed attempts.\n";
        return false;
    }

public:
    customer(vector<account> &acc) : accounts(acc) {}

    bool login()
    {
        int acc_no;

        while (true)
        {
            cout << "Enter account number: ";
            cin >> acc_no;

            if (!cin.fail())
                break;

            cout << "Invalid input. Try again.\n";
            clear_input();
        }

        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].account_number == acc_no)
            {
                if (accounts[i].locked)
                {
                    cout << "Account is locked.\n";
                    return false;
                }

                if (verify_pin(accounts[i]))
                {
                    logged_in_index = i;
                    return true;
                }

                return false;
            }
        }

        cout << "Account not found.\n";
        return false;
    }

    void check_balance()
    {
        cout << "Current Balance: "
             << accounts[logged_in_index].balance << endl;
    }

    void deposit_money()
    {
        double amount;

        while (true)
        {
            cout << "Enter deposit amount: ";
            cin >> amount;

            if (!cin.fail() && amount > 0)
                break;

            cout << "Invalid amount. Try again.\n";
            clear_input();
        }

        accounts[logged_in_index].balance += amount;

        cout << "Deposit successful.\n";
        cout << "Updated Balance: "
             << accounts[logged_in_index].balance << endl;
    }

    void withdraw_money()
    {
        double amount;

        while (true)
        {
            cout << "Enter amount: ";
            cin >> amount;

            if (!cin.fail() && amount > 0)
                break;

            cout << "Invalid amount. Try again.\n";
            clear_input();
        }

        if (accounts[logged_in_index].balance - amount <
            account::minimum_balance)
        {
            cout << "Minimum balance violation.\n";
            return;
        }

        accounts[logged_in_index].balance -= amount;

        cout << "Withdrawal successful.\n";
        cout << "Updated Balance: "
             << accounts[logged_in_index].balance << endl;
    }

    void transfer_money()
    {
        int receiver_acc;
        double amount;

        while (true)
        {
            cout << "Enter receiver account number: ";
            cin >> receiver_acc;

            if (!cin.fail())
                break;

            cout << "Invalid input. Try again.\n";
            clear_input();
        }

        if (accounts[logged_in_index].account_number == receiver_acc)
        {
            cout << "Cannot transfer to same account.\n";
            return;
        }

        while (true)
        {
            cout << "Enter amount: ";
            cin >> amount;

            if (!cin.fail() && amount > 0)
                break;

            cout << "Invalid amount. Try again.\n";
            clear_input();
        }

        for (auto &acc : accounts)
        {
            if (acc.account_number == receiver_acc)
            {
                if (accounts[logged_in_index].balance - amount <
                    account::minimum_balance)
                {
                    cout << "Minimum balance violation.\n";
                    return;
                }

                accounts[logged_in_index].balance -= amount;
                acc.balance += amount;

                cout << "Transfer successful.\n";
                cout << "Your Updated Balance: "
                     << accounts[logged_in_index].balance << endl;
                return;
            }
        }

        cout << "Receiver not found.\n";
    }

    void logout()
    {
        logged_in_index = -1;
    }
};

void audit_account(account &acc)
{
    cout << "\n--- Account Audit ---\n";
    cout << "Account Number: " << acc.account_number << endl;
    cout << "Holder Name: " << acc.holder_name << endl;
    cout << "Balance: " << acc.balance << endl;
    cout << "Status: " << (acc.locked ? "Locked" : "Active") << endl;
}

int main()
{
    vector<account> accounts;

    manager mgr(accounts);
    customer cust(accounts);

    int role_choice;

    while (true)
    {
        cout << "\n1. Login as Manager\n";
        cout << "2. Login as Customer\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> role_choice;

        if (cin.fail())
        {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (role_choice == 1)
        {
            if (mgr.login())
            {
                int choice;
                while (true)
                {
                    cout << "\n1. Create Account\n";
                    cout << "2. List All Accounts\n";
                    cout << "3. Audit Account\n";
                    cout << "4. Logout\n";
                    cout << "Enter choice: ";
                    cin >> choice;

                    if (choice == 1)
                        mgr.create_account();
                    else if (choice == 2)
                        mgr.list_all_accounts();
                    else if (choice == 3)
                        mgr.audit();
                    else if (choice == 4)
                        break;
                    else
                        cout << "Invalid option.\n";
                }
            }
            else
                cout << "Manager login failed.\n";
        }
        else if (role_choice == 2)
        {
            if (cust.login())
            {
                int choice;
                while (true)
                {
                    cout << "\n1. Check Balance\n";
                    cout << "2. Deposit\n";
                    cout << "3. Withdraw\n";
                    cout << "4. Transfer\n";
                    cout << "5. Logout\n";
                    cout << "Enter choice: ";
                    cin >> choice;

                    if (choice == 1)
                        cust.check_balance();
                    else if (choice == 2)
                        cust.deposit_money();
                    else if (choice == 3)
                        cust.withdraw_money();
                    else if (choice == 4)
                        cust.transfer_money();
                    else if (choice == 5)
                    {
                        cust.logout();
                        break;
                    }
                    else
                        cout << "Invalid option.\n";
                }
            }
        }
        else if (role_choice == 3)
        {
            return 0;
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }
}
