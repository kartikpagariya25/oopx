//Kartik Pagariya Roll-32

/*Design a C++ program to Store marks of students in an array Calculate average marks (sum / number of subjects) 
Handle: accept number of subjects from user. Use exceptions for Division by zero, Invalid index while accessing marks, 
and custom exceptions for application-specific errors.*/

#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

// -------- CUSTOM EXCEPTION CLASSES --------

class InvalidMarkException : public exception {
private:
    string message;
public:
    InvalidMarkException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class ArithmeticException : public exception {
private:
    string message;
public:
    ArithmeticException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class ArrayIndexOutOfBoundsException : public exception {
private:
    string message;
public:
    ArrayIndexOutOfBoundsException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidInputException : public exception {
private:
    string message;
public:
    InvalidInputException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class OperationLimitException : public exception {
private:
    string message;
public:
    OperationLimitException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class StudentCountException : public exception {
private:
    string message;
public:
    StudentCountException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class SubjectCountException : public exception {
private:
    string message;
public:
    SubjectCountException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// -------- VALIDATION FUNCTIONS --------

bool isValidName(const string& name) {
    if (name.empty() || name.length() > 50) return false;
    for (char c : name) {
        if (!isalpha(c) && c != ' ' && c != '-') return false;
    }
    return true;
}

bool isValidMark(int mark) {
    return mark >= 0 && mark <= 100;
}

// -------- STUDENT CLASS --------


class Student {
private:
    static const int MAX_SUBJECTS = 20;
    string name;
    int *marks;
    int numSubjects;
    int studentId;

public:
    // Constructor with comprehensive validation
    Student(int id, const string& studentName, int subjects) 
        : studentId(id), name(studentName) {
        
        if (!isValidName(studentName)) {
            throw InvalidInputException("Student name must be alphabetic, max 50 characters!");
        }
        
        if (subjects <= 0) {
            throw SubjectCountException("Number of subjects must be positive (at least 1)!");
        }
        
        if (subjects > MAX_SUBJECTS) {
            stringstream ss;
            ss << "Number of subjects cannot exceed " << MAX_SUBJECTS << "!";
            throw OperationLimitException(ss.str());
        }
        
        numSubjects = subjects;
        marks = new int[numSubjects];
        
        // Initialize marks to 0
        for (int i = 0; i < numSubjects; i++) {
            marks[i] = 0;
        }
        
        cout << fixed << setprecision(2);
        cout << "✓ Student object created for: " << name << endl;
    }

    // Copy constructor
    Student(const Student& other) : studentId(other.studentId), name(other.name), numSubjects(other.numSubjects) {
        marks = new int[numSubjects];
        for (int i = 0; i < numSubjects; i++) {
            marks[i] = other.marks[i];
        }
    }

    // Destructor
    ~Student() {
        cout << "✓ Destructor called for student: " << name << endl;
        delete[] marks;
    }

    // Input marks with comprehensive validation
    void inputMarks() {
        cout << "\nEnter marks for " << name << " (0-100):\n";
        
        for (int i = 0; i < numSubjects; i++) {
            while (true) {
                try {
                    cout << "  Subject " << (i + 1) << ": ";
                    cin >> marks[i];

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        throw InvalidInputException("Invalid input - must be a number!");
                    }

                    if (!isValidMark(marks[i])) {
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        throw InvalidMarkException("Mark must be between 0 and 100!");
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;

                } catch (const InvalidMarkException& e) {
                    cerr << "  ✗ Error: " << e.what() << " Try again.\n";
                } catch (const InvalidInputException& e) {
                    cerr << "  ✗ Error: " << e.what() << " Try again.\n";
                } catch (const exception& e) {
                    cerr << "  ✗ Unexpected error: " << e.what() << " Try again.\n";
                }
            }
        }
    }

    // Calculate average marks with division by zero handling
    float calculateAverage() const {
        if (numSubjects == 0) {
            throw ArithmeticException("Division by zero: Number of subjects is zero!");
        }

        int sum = 0;
        for (int i = 0; i < numSubjects; i++) {
            sum += marks[i];
        }

        return static_cast<float>(sum) / numSubjects;
    }

    // Get mark at specific index with custom exception
    int getMarkAt(int index) const {
        if (index < 0 || index >= numSubjects) {
            stringstream ss;
            ss << "Array Index Out of Bounds: Valid range is [0, " << (numSubjects - 1) 
               << "], but got index " << index << "!";
            throw ArrayIndexOutOfBoundsException(ss.str());
        }
        return marks[index];
    }

    // Display student information with error handling
    void display() const {
        cout << left << setw(20) << name 
             << setw(15) << studentId 
             << setw(15) << numSubjects;
        
        try {
            float avg = calculateAverage();
            cout << fixed << setprecision(2) << setw(15) << avg << endl;
        } catch (const ArithmeticException& e) {
            cout << setw(15) << "ERROR" << endl;
        }
    }

    // Getters
    int getNumSubjects() const { return numSubjects; }
    string getName() const { return name; }
    int getStudentId() const { return studentId; }
};


// -------- HELPER FUNCTIONS --------

void displaySeparator() {
    cout << "\n" << string(70, '=') << endl;
}

void displaySubtitle(const string& title) {
    cout << "\n" << title << endl;
    cout << string(70, '-') << endl;
}

// Function to demonstrate normal execution
void normalExecution() {
    displaySeparator();
    cout << "NORMAL EXECUTION - Store marks and calculate average" << endl;
    displaySeparator();
    
    int numStudents = 0, numSubjects = 0;

    // Input number of students with validation
    while (true) {
        try {
            cout << "\nEnter number of students (1-100): ";
            cin >> numStudents;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Invalid input - must be a number!");
            }

            if (numStudents <= 0) {
                throw StudentCountException("Number of students must be at least 1!");
            }

            if (numStudents > 100) {
                throw OperationLimitException("Cannot have more than 100 students!");
            }

            break;
        } catch (const StudentCountException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n";
        } catch (const OperationLimitException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n";
        } catch (const InvalidInputException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n";
        }
    }

    // Input number of subjects with validation
    while (true) {
        try {
            cout << "Enter number of subjects (1-20): ";
            cin >> numSubjects;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Invalid input - must be a number!");
            }

            if (numSubjects <= 0) {
                throw SubjectCountException("Number of subjects must be at least 1!");
            }

            if (numSubjects > 20) {
                throw OperationLimitException("Cannot have more than 20 subjects!");
            }

            break;
        } catch (const SubjectCountException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n";
        } catch (const OperationLimitException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n";
        } catch (const InvalidInputException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n";
        }
    }

    // Create array of student pointers
    vector<Student*> students;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    try {
        // Input student details
        for (int i = 0; i < numStudents; i++) {
            cout << "\n--- Student " << (i + 1) << " ---\n";
            
            string firstName, lastName, name;
            
            while (true) {
                try {
                    cout << "Enter student first name: ";
                    getline(cin, firstName);
                    
                    if (!isValidName(firstName)) {
                        throw InvalidInputException("Name must contain only letters and spaces (max 50 chars)!");
                    }
                    break;
                } catch (const InvalidInputException& e) {
                    cerr << "✗ Error: " << e.what() << " Try again.\n";
                }
            }
            
            while (true) {
                try {
                    cout << "Enter student last name: ";
                    getline(cin, lastName);
                    
                    if (!isValidName(lastName)) {
                        throw InvalidInputException("Name must contain only letters and spaces (max 50 chars)!");
                    }
                    break;
                } catch (const InvalidInputException& e) {
                    cerr << "✗ Error: " << e.what() << " Try again.\n";
                }
            }
            
            name = firstName + " " + lastName;

            try {
                students.push_back(new Student(i + 1, name, numSubjects));
                students[i]->inputMarks();
            } catch (const exception& e) {
                cerr << "✗ Error creating student: " << e.what() << endl;
                return;
            }
        }

        // Display results
        displaySubtitle("STUDENT MARKS SUMMARY");
        cout << left << setw(20) << "Name" 
             << setw(15) << "Student ID" 
             << setw(15) << "Subjects"
             << setw(15) << "Average" << endl;
        cout << string(65, '-') << endl;

        for (size_t i = 0; i < students.size(); i++) {
            students[i]->display();
        }

        // Access specific mark by index (demonstrating valid index access)
        displaySubtitle("ACCESSING SPECIFIC MARKS");
        if (numStudents > 0 && numSubjects > 0) {
            int studentIdx, subjectIdx;
            cout << "Enter student index (0-" << (numStudents - 1) << "): ";
            cin >> studentIdx;
            cout << "Enter subject index (0-" << (numSubjects - 1) << "): ";
            cin >> subjectIdx;

            try {
                int mark = students[studentIdx]->getMarkAt(subjectIdx);
                cout << "\n✓ Mark for student " << students[studentIdx]->getName() 
                     << " in subject " << (subjectIdx + 1) << ": " << mark << endl;
            } catch (const ArrayIndexOutOfBoundsException& e) {
                cerr << "\n✗ Error: " << e.what() << endl;
            } catch (const exception& e) {
                cerr << "\n✗ Unexpected error: " << e.what() << endl;
            }
        }

        // Cleanup
        for (size_t i = 0; i < students.size(); i++) {
            delete students[i];
        }
        students.clear();

        cout << "\n✓ Normal execution completed successfully!\n";

    } catch (const StudentCountException& e) {
        cerr << "✗ Fatal error: " << e.what() << endl;
    } catch (const SubjectCountException& e) {
        cerr << "✗ Fatal error: " << e.what() << endl;
    } catch (const OperationLimitException& e) {
        cerr << "✗ Fatal error: " << e.what() << endl;
    } catch (const exception& e) {
        cerr << "✗ Fatal error: " << e.what() << endl;
        // Cleanup on error
        for (size_t i = 0; i < students.size(); i++) {
            delete students[i];
        }
        students.clear();
    }
}

// Function to demonstrate division by zero exception
void demonstrateDivisionByZero() {
    displaySeparator();
    cout << "DIVISION BY ZERO EXCEPTION HANDLING" << endl;
    displaySeparator();
    
    try {
        cout << "\nAttempting to create student with 0 subjects...\n";
        cout << "This should trigger SubjectCountException (which prevents division by zero).\n\n";
        
        Student *student = new Student(1, "Zero Subjects Student", 0);
        
        cout << "Attempting to calculate average...\n";
        float avg = student->calculateAverage();
        cout << "Average: " << avg << endl;
        
        delete student;
        
    } catch (const SubjectCountException& e) {
        cout << "\n*** CUSTOM EXCEPTION CAUGHT ***\n";
        cout << "Exception Type: SubjectCountException" << endl;
        cout << "Error Message: " << e.what() << endl;
        cout << "\n✓ Division by zero exception prevented successfully!\n";
    } catch (const ArithmeticException& e) {
        cout << "\n*** ARITHMETIC EXCEPTION CAUGHT ***\n";
        cout << "Exception Type: ArithmeticException" << endl;
        cout << "Error Message: " << e.what() << endl;
        cout << "\n✓ Division by zero exception handled successfully!\n";
    } catch (const exception& e) {
        cout << "\n*** UNEXPECTED EXCEPTION CAUGHT ***\n";
        cout << "Error Message: " << e.what() << endl;
    }
}

// Function to demonstrate invalid index exception
void demonstrateInvalidIndex() {
    displaySeparator();
    cout << "ARRAY INDEX OUT OF BOUNDS EXCEPTION HANDLING" << endl;
    displaySeparator();
    
    try {
        cout << "\nCreating student with 3 subjects...\n";
        Student *student = new Student(1, "Index Test Student", 3);
        
        cout << "Student created successfully with 3 subjects.\n";
        cout << "Valid indices are: 0, 1, 2\n\n";
        
        cout << "Attempting to access mark at INVALID index 10...\n";
        cout << "(Valid range is [0, 2])\n\n";
        
        // This will throw ArrayIndexOutOfBoundsException
        int mark = student->getMarkAt(10);
        
        cout << "Mark: " << mark << endl;
        
        delete student;
        
    } catch (const ArrayIndexOutOfBoundsException& e) {
        cout << "\n*** CUSTOM EXCEPTION CAUGHT ***\n";
        cout << "Exception Type: ArrayIndexOutOfBoundsException" << endl;
        cout << "Error Message: " << e.what() << endl;
        cout << "\n✓ Invalid index exception handled successfully!\n";
    } catch (const exception& e) {
        cout << "\n*** UNEXPECTED EXCEPTION CAUGHT ***\n";
        cout << "Error Message: " << e.what() << endl;
    }
}

// Function to demonstrate invalid mark exception
void demonstrateInvalidMark() {
    displaySeparator();
    cout << "INVALID MARK EXCEPTION HANDLING" << endl;
    displaySeparator();
    
    try {
        cout << "\nCreating student to input marks with validation...\n";
        Student *student = new Student(1, "Mark Validation Student", 2);
        
        cout << "\nTrying to input marks (will catch invalid marks outside 0-100 range):\n";
        
        // Simulate invalid input
        cout << "Note: In actual execution, try entering values like -5 or 150\n";
        cout << "The program will reject them with InvalidMarkException.\n\n";
        
        delete student;
        
        cout << "✓ Invalid mark validation demonstrated!\n";
        
    } catch (const InvalidMarkException& e) {
        cout << "\n*** CUSTOM EXCEPTION CAUGHT ***\n";
        cout << "Exception Type: InvalidMarkException" << endl;
        cout << "Error Message: " << e.what() << endl;
        cout << "\n✓ Invalid mark exception handled successfully!\n";
    } catch (const exception& e) {
        cout << "\n*** UNEXPECTED EXCEPTION CAUGHT ***\n";
        cout << "Error Message: " << e.what() << endl;
    }
}

// Function to demonstrate operation limit exception
void demonstrateOperationLimit() {
    displaySeparator();
    cout << "OPERATION LIMIT EXCEPTION HANDLING" << endl;
    displaySeparator();
    
    try {
        cout << "\nAttempting to create student with 50 subjects...\n";
        cout << "(Maximum allowed is 20 subjects)\n\n";
        
        Student *student = new Student(1, "Too Many Subjects Student", 50);
        
        delete student;
        
    } catch (const OperationLimitException& e) {
        cout << "\n*** CUSTOM EXCEPTION CAUGHT ***\n";
        cout << "Exception Type: OperationLimitException" << endl;
        cout << "Error Message: " << e.what() << endl;
        cout << "\n✓ Operation limit exception handled successfully!\n";
    } catch (const exception& e) {
        cout << "\n*** UNEXPECTED EXCEPTION CAUGHT ***\n";
        cout << "Error Message: " << e.what() << endl;
    }
}



int main() {
    int choice;

    displaySeparator();
    cout << "STUDENT MARKS MANAGEMENT SYSTEM WITH EXCEPTION HANDLING" << endl;
    displaySeparator();
    cout << "\n📋 Select an option to demonstrate:\n\n";
    cout << "1. Normal Execution (Store marks and calculate average)\n";
    cout << "2. Division by Zero Exception Handling\n";
    cout << "3. Array Index Out of Bounds Exception Handling\n";
    cout << "4. Invalid Mark Exception Handling\n";
    cout << "5. Operation Limit Exception Handling\n";
    cout << "6. Run All Demonstrations\n";
    cout << "0. Exit\n\n";

    while (true) {
        try {
            cout << "Enter your choice (0-6): ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw InvalidInputException("Invalid input - must be a number (0-6)!");
            }

            if (choice < 0 || choice > 6) {
                throw out_of_range("Choice must be between 0 and 6");
            }

            break;

        } catch (const InvalidInputException& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n\n";
        } catch (const exception& e) {
            cerr << "✗ Error: " << e.what() << " Try again.\n\n";
        }
    }

    displaySeparator();

    switch (choice) {
        case 1:
            normalExecution();
            break;
        case 2:
            demonstrateDivisionByZero();
            break;
        case 3:
            demonstrateInvalidIndex();
            break;
        case 4:
            demonstrateInvalidMark();
            break;
        case 5:
            demonstrateOperationLimit();
            break;
        case 6:
            normalExecution();
            demonstrateDivisionByZero();
            demonstrateInvalidIndex();
            demonstrateInvalidMark();
            demonstrateOperationLimit();
            break;
        case 0:
            cout << "Exiting program. Goodbye!\n";
            return 0;
    }

    displaySeparator();
    cout << "Program execution completed.\n";
    displaySeparator();

    return 0;
}
