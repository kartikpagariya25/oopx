

#include <iostream>
#include <limits>
using namespace std;

class SensorBuffer {
    float *readings;
    int size;
    int bufferId;

public:
    SensorBuffer(int s, int id) {
        bufferId = id;
        size = s;
        readings = new float[size];
        cout << "Constructor called for SensorBuffer " << bufferId
             << " at address " << this << endl;

        for (int i = 0; i < size; i++) {
            while (true) {
                cout << "Enter reading " << i + 1 << ": ";
                cin >> readings[i];

                if (cin.fail() || cin.peek() != '\n') {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Enter a single numeric value.\n";
                } else {
                    break;
                }
            }
        }
    }

    ~SensorBuffer() {
        cout << "Destructor called for SensorBuffer " << bufferId
             << " at address " << this << endl;
        delete[] readings;
    }
};

int main() {
    int buffers, readingsCount;

    cout << "Enter number of sensor buffers: ";
    cin >> buffers;

    cout << "Enter number of readings per buffer: ";
    cin >> readingsCount;

    SensorBuffer **bufferList = new SensorBuffer*[buffers];

    for (int i = 0; i < buffers; i++) {
        cout << "\nSensor Buffer " << i + 1 << endl;
        bufferList[i] = new SensorBuffer(readingsCount, i + 1);
    }

    for (int i = buffers - 1; i >= 0; i--) {
        delete bufferList[i];
    }

    delete[] bufferList;

    return 0;
}
