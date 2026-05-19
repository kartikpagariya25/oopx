#include <iostream>

using namespace std;

class MyClass {
private:
    int* data;
public:
    MyClass(int val) {
        data = new int(val);
        cout << "Constructor called" << endl;
    }

    // Copy constructor
    MyClass(const MyClass& other) {
        data = new int(*(other.data));

        cout << "Copy constructor called" << endl;
    }

    ~MyClass() {
        delete data;
        cout << "Destructor called" << endl;
    }

    void display() {
        cout << "Value: " << *data << endl;
    }
};


int main() {
    MyClass obj1(10);
    obj1.display();

    MyClass obj2 = obj1; 
    obj2.display();

    return 0;
}