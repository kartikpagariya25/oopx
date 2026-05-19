#include<iostream>
using namespace std;

//basic default constructor and destructor
class sample
{
    public: 
    sample()
    {
        cout<<"Default Constructor called"<<endl;
    }
    ~sample()
    {
        cout<<"Construtor destroyed"<<endl;
    }
};



int main()
{
    int n;
    cout<<"enter n:";
    cin>>n;
    sample* s1 = new sample[n]; //default constructor called
    delete[] s1; 
    return 0;
}