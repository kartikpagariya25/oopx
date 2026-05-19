//simple program to demonstrate friend functions in C++

// #include<iostream>
// using namespace std;

// class Box
// {
//     private:
//     double length;
//     double width;
//     double height;

//     public:
//     Box(double l, double w, double h)
//     {
//         length = l;
//         width = w;
//         height = h;
//     }
//     friend void printarea(Box b);  //friend function se hum class ke private data memebers access kar skte hai.
// };

// void printarea(Box b)
// {
//     cout<<"The area of the box is : "<<b.length * b.width * b.height<<endl;
// }



// int main()
// {
//     Box b1(2.0, 5.0, 6.0);
//     printarea(b1);
//     return 0;
// }

/*[11:30 am, 05/02/2026] Swati Joshi Mam Aids: Write a C++ program to create a Student class with the following: 
Private data members: Roll Number, Name, Marks of five subjects, Percentage, 
Result Division 
Public members: Parameterized constructor, destructor, functions to calculate 
percentage, determine grade/division, and display student details
[11:30 am, 05/02/2026] Swati Joshi Mam Aids: Implement a friend function comparePercentage() that takes two Student objects 
and displays the one with the higher percentage.*/
#include <iostream>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

class student {
private:
    int rollnumber;
    string name;
    float marks[5];
    float percentage;
    string resultdivision;

public:
    student(int r, string n, float m[]) {
        rollnumber = r;
        name = n;
        for (int i = 0; i < 5; i++) {
            marks[i] = m[i];
        }
        calculatepercentage();
        determinedivision();
    }

    ~student() {
        cout << "\nDestructor called for roll number " << rollnumber << endl;
    }

    void calculatepercentage() {
        float sum = 0;
        for (int i = 0; i < 5; i++) {
            sum += marks[i];
        }
        percentage = sum / 5;
    }

    void determinedivision() {
        if (percentage >= 60)
            resultdivision = "First Division";
        else if (percentage >= 45)
            resultdivision = "Second Division";
        else if (percentage >= 33)
            resultdivision = "Third Division";
        else
            resultdivision = "Fail";
    }

    void displaydetails() const {
        cout << "\nRoll Number: " << rollnumber;
        cout << "\nName: " << name;
        cout << "\nMarks: ";
        for (int i = 0; i < 5; i++) {
            cout << marks[i] << " ";
        }
        cout << "\nPercentage: " << percentage << "%";
        cout << "\nResult Division: " << resultdivision << endl;
    }

    friend void comparepercentage(const student&, const student&);
};

void comparepercentage(const student& s1, const student& s2) {
    cout << "\n--- Percentage Comparison ---\n";
    if (s1.percentage > s2.percentage)
    {
        cout << "Student with higher percentage:\n";
        s1.displaydetails();
    }
        
    else if (s2.percentage > s1.percentage)
    {
        cout << "Student with higher percentage:\n";
        s2.displaydetails();
    }
        
    else {
        cout << "Both students have equal percentage\n";
        s1.displaydetails();
        s2.displaydetails();
    }
}

int inputroll() {
    int roll;
    while (true) {
        cout << "Enter roll number: ";
        cin >> roll;

        if (!cin.fail() && roll > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return roll;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid roll number. Enter a positive integer.\n";
    }
}

string inputname() {
    string name;
    while (true) {
        cout << "Enter name: ";
        getline(cin, name);

        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            continue;
        }

        bool valid = true;
        for (char ch : name) {
            if (!isalpha(ch) && ch != ' ') {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Invalid name. Only alphabets and spaces are allowed.\n";
            continue;
        }

        return name;
    }
}

void inputmarks(float m[]) {
    for (int i = 0; i < 5; i++) {
        while (true) {
            cout << "Enter marks for subject " << i + 1 << " (0-100): ";
            cin >> m[i];

            if (!cin.fail() && m[i] >= 0 && m[i] <= 100)
                break;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid marks. Enter value between 0 and 100.\n";
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    float marks1[5], marks2[5];

    cout << "\nEnter details of student 1\n";
    int roll1 = inputroll();
    string name1 = inputname();
    inputmarks(marks1);

    cout << "\nEnter details of student 2\n";
    int roll2 = inputroll();
    string name2 = inputname();
    inputmarks(marks2);

    student s1(roll1, name1, marks1);
    student s2(roll2, name2, marks2);

    cout << "\n--- student 1 details ---";
    s1.displaydetails();

    cout << "\n--- student 2 details ---";
    s2.displaydetails();

    comparepercentage(s1, s2);

    return 0;
}




// #include<iostream>
// #include<string>
// #include<limits>
// using namespace std;

// int main(){
//     string surname;

//     cin.ignore(numeric_limits<streamsize>::max(), ' '); 
//     getline(cin, surname);                              

//     cout << "Surname: " << surname;
//     return 0;
// }