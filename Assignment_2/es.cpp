/*Design a class ExamSession that allocates memory for storing answers of a student.
Create an array of ExamSession objects and observe the order in which constructors and destructors are invoked.
use dynamic memory allocation*/


//note: dont use hardcoded values for number of students and questions. Take input from user.

#include <iostream>
using namespace std;

class ExamSession {
    char *answers;
    int questions;
    int studentId;

public:
    ExamSession(int q, int id) {
        studentId = id;
        questions = q;
        answers = new char[questions];
        cout << "Constructor called for Student " << studentId
             << " at address " << this << endl;
        for (int i = 0; i < questions; i++) {
            cout << "Enter answer for Question " << i + 1 << ": ";
            cin >> answers[i];
        }
    }

    ~ExamSession() {
        cout << "Destructor called for Student " << studentId
             << " at address " << this << endl;
        delete[] answers;
    }
};

int main() {
    int students, questions;

    cout << "Enter number of students: ";
    cin >> students;

    cout << "Enter number of questions per student: ";
    cin >> questions;

    ExamSession **sessions = new ExamSession*[students];

    for (int i = 0; i < students; i++) {
        cout << "\nStudent " << i + 1 << endl;
        sessions[i] = new ExamSession(questions, i + 1);
    }

    for (int i = students - 1; i >= 0; i--) {
        delete sessions[i];
    }

    delete[] sessions;

    return 0;
}
