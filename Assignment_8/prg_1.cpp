#include<iostream>
using namespace std;

// //strong Composition

// class Room
// {
//     public:
//         void display()
//         {
//             cout<<"This is a room" <<endl;
//         }
// };

// class House
// {
//     private:
//         Room r;
    
//     public:
//         void showhouse()
//         {
//             cout<<"This is a house" <<endl;
//             r.display();
//         }
// };

// int main()
// {
//     House h;
//     h.showhouse();
//     return 0;
// }



//weak composition

class Laptop
{
    public:
        void display()
        {
            cout<<"Laptop is available"<<endl;
        }
};

class student
{
    private:
        Laptop *l;
    public:
        student(Laptop *ptr)
        {
            l = ptr;
        }
        void useLaptop()
        {
            cout<<"Student is using Laptop"<<endl;
            l->display();
        }
};


int main()
{
    Laptop l;
    student s(&l);
    s.useLaptop();
    return 0;
}