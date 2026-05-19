//inheritance assignment.

#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <iomanip>

using namespace std;

// -------- Validation Functions --------

bool isAlphabet(const string &s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isalpha(c) && c != ' ')
            return false;
    }
    return true;
}

bool isNumeric(const string &s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c))
            return false;
    }
    return true;
}

// -------- Base Class --------

class Employee {

private:
    int Emp_id;
    string Mobile_no;

protected:
    string Emp_name;
    string Address;
    string Mail_id;
    double BP;

public:

    void inputEmployeeDetails() {

        while (true) {
            cout << "Enter Employee Name: ";
            getline(cin, Emp_name);
            if (isAlphabet(Emp_name))
                break;
            cout << "Invalid name.\n";
        }

        while (true) {
            cout << "Enter Employee ID: ";
            cin >> Emp_id;
            if (cin.fail() || Emp_id <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid ID.\n";
            } else break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Address: ";
        getline(cin, Address);

        while (true) {
            cout << "Enter Mail ID: ";
            getline(cin, Mail_id);
            if (Mail_id.find('@') != string::npos &&
                Mail_id.find('.') != string::npos)
                break;
            cout << "Invalid Mail ID.\n";
        }

        while (true) {
            cout << "Enter Mobile Number (10 digits): ";
            getline(cin, Mobile_no);
            if (isNumeric(Mobile_no) && Mobile_no.length() == 10)
                break;
            cout << "Invalid Mobile Number.\n";
        }

        while (true) {
            cout << "Enter Basic Pay: ";
            cin >> BP;
            if (cin.fail() || BP <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid Basic Pay.\n";
            } else break;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void calculateSalary(double &DA, double &HRA,
                         double &PF, double &SCF,
                         double &Gross, double &Net) {

        DA = 0.52 * BP;
        HRA = 0.27 * BP;
        PF = 0.12 * BP;
        SCF = 0.001 * BP;

        Gross = BP + DA + HRA;
        Net = Gross - (PF + SCF);
    }
};

// -------- Derived Class --------

class Programmer : public Employee {

public:
    void generatePayslip() {

        double DA, HRA, PF, SCF, Gross, Net;
        calculateSalary(DA, HRA, PF, SCF, Gross, Net);

        cout << fixed << setprecision(2);

        cout << "\n---------------------------------------------------------------\n";
        cout << left << setw(20) << "Employee Name" << ": " << Emp_name << endl;
        cout << left << setw(20) << "Basic Pay" << ": " << BP << endl;
        cout << "---------------------------------------------------------------\n";

        cout << left << setw(20) << "Component"
             << right << setw(15) << "Amount" << endl;

        cout << "---------------------------------------------------------------\n";

        cout << left << setw(20) << "Dearness Allowance"
             << right << setw(15) << DA << endl;

        cout << left << setw(20) << "HRA"
             << right << setw(15) << HRA << endl;

        cout << left << setw(20) << "Provident Fund"
             << right << setw(15) << PF << endl;

        cout << left << setw(20) << "Staff Club Fund"
             << right << setw(15) << SCF << endl;

        cout << "---------------------------------------------------------------\n";

        cout << left << setw(20) << "Gross Salary"
             << right << setw(15) << Gross << endl;

        cout << left << setw(20) << "Net Salary"
             << right << setw(15) << Net << endl;

        cout << "---------------------------------------------------------------\n";
    }
};

class TeamLead : public Programmer {};
class AssistantProjectManager : public Programmer {};
class ProjectManager : public Programmer {};

// -------- Main --------

int main() {

    int choice;

    do {

        cout << "\n===== EMPLOYEE PAYROLL SYSTEM =====\n";
        cout << "1. Programmer\n";
        cout << "2. Team Lead\n";
        cout << "3. Assistant Project Manager\n";
        cout << "4. Project Manager\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

            case 1: {
                Programmer p;
                p.inputEmployeeDetails();
                p.generatePayslip();
                break;
            }

            case 2: {
                TeamLead t;
                t.inputEmployeeDetails();
                t.generatePayslip();
                break;
            }

            case 3: {
                AssistantProjectManager a;
                a.inputEmployeeDetails();
                a.generatePayslip();
                break;
            }

            case 4: {
                ProjectManager pm;
                pm.inputEmployeeDetails();
                pm.generatePayslip();
                break;
            }

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid option.\n";
        }

    } while (choice != 5);

    return 0;
}