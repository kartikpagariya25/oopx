/*Design a base class Shape with two double-type data members to represent the 
dimensions of the shape. Include member functions to input the dimensions and a 
pure virtual function compute_area() for calculating the area. 
Derive two classes: Triangle and Rectangle from Shape and override the 
compute_area() function to calculate the area according to the specific shape. 
Write a program that: 
a) Accepts the dimensions of a triangle or rectangle from the user. 
b) Uses dynamic binding to call the appropriate compute_area() function.  
c) Displays the calculated area of the shape.*/


#include <iostream>
using namespace std;


class Shape
{
protected:
    double dim1, dim2;

public:

    void input()
    {
        cout << "Enter first dimension: ";
        cin >> dim1;

        cout << "Enter second dimension: ";
        cin >> dim2;
    }

    virtual double compute_area() = 0;
};



class Triangle : public Shape
{
public:
    double compute_area()
    {
        return 0.5 * dim1 * dim2;
    }
};



class Rectangle : public Shape
{
public:
    double compute_area()
    {
        return dim1 * dim2;
    }
};


int main()
{
    Shape *shape;  
    int choice;

    cout << "Choose Shape\n";
    cout << "1. Triangle\n";
    cout << "2. Rectangle\n";
    cout << "Enter your choice: ";
    cin >> choice;

    if(choice == 1)
    {
        shape = new Triangle();
    }
    else if(choice == 2)
    {
        shape = new Rectangle();
    }
    else
    {
        cout << "Invalid choice";
        return 0;
    }

    shape->input();  

    cout << "Area = " << shape->compute_area() << endl;

    delete shape;

    return 0;
}