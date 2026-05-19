#include <iostream>
#include <limits>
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
            while (true) {
                cout << "Enter answer for Question " << i + 1 << ": ";
                cin >> answers[i];

                if (cin.fail() || cin.peek() != '\n') {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Enter only one character.\n";
                } else {
                    break;
                }
            }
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
