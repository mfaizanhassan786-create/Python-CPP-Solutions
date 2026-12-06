#include<iostream>
using namespace std;
int main()
{
    int years, month=12, weeks=84, days = 365;
    double hours;
    hours = 1  * month * weeks * days;
    cout<<"Enter your age in the years: ";
    cin>>years;
    cout<<"Your age in the total Months are :"<< years * month << endl;
    cout<<"Your age in the total Weeks are :"<< years * month * weeks << endl;
    cout<<"Your age in the total Days are: "<< years * month * weeks * days << endl;
    cout<<"Your age in the total hours are: "<< years * hours << endl;

}
