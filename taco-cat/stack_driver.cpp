/*
Author: Oche Tony Ali
Date: 4/15/26
Purpose: For Stack Test File
*/
#include <iostream>
#include "stack.hpp"

using namespace std;

int main(){
    Stack *test = new Stack();
    test->push("Hello");
    test->push("Hola");
    cout << test->count() <<endl; //prints size of array
    test->print(); //print check if can be used
    cout << test->pop() <<endl; //check if it returns on pop
    test->pop();
    cout << test->isEmpty() <<endl; //check if it knows its empty
    cout << test->isFull() <<endl; //check if it knows its not full
    test->print(); //print check if can be emptied
    test->push("Bonjour");
    test->push("Nihao");
    test->print(); //check if can hold more than 1
    cout << test->isEmpty() << endl; //check if empty knows if not empty
    cout << test->top() << endl; //check if top works
    cout << "Test suceeded if you see 2 Hello Hola Hola 1 0 Bonjour Nihao 0 Nihao" << endl;
}