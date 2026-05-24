/*
    Author: Oche Tony Ali :)
    Purpose: Name class for git hw
    Date: 3/2/26
    Cite: the textbook and other class resources
*/
#include <iostream>
#include <string>
using namespace std;
class Person{
    public:
        Person(string input){
            name = input;
        }
        void greet(){
            cout << "Hello " << name << "!" << endl;
        }
    private:
    string name;
};
int main(){
    string input;
    string input2;
    cout << "Please print your name" << endl;
    cin >> input;
    Person *ptr = new Person(input);
    ptr->greet();
}