/*
Author: Oche Tony Ali
Date: 4/15/26
Purpose: For Queue Test File
*/
#include <iostream>
#include "queue.hpp"

using namespace std;

int main(){
    char* hello = "Hello";
    char* hola = "Hola";
    char* bonjour = "Bonjour";
    char* nihao = "Nihao";
    Queue *test = new Queue();
    test->enqueue(hello);
    test->enqueue(hola);
    cout << test->size() <<endl; //prints size of array
    test->printQueue(); //print check if can be used
    cout << test->dequeue() <<endl; //check if it returns on pop
    test->dequeue();
    cout << test->isEmpty() <<endl; //check if it knows its empty
    cout << test->isFull() <<endl; //check if it knows its not full
    test->printQueue(); //print check if can be emptied
    test->enqueue(bonjour);
    test->enqueue(nihao);
    test->printQueue(); //check if can hold more than 1
    cout << test->isEmpty() << endl; //check if empty knows if not empty
    cout << test->head() << endl; //check if top works
    cout << "Test suceeded if you see 2 Hello Hola Hello 1 0 Queue is empty Bonjour Nihao 0 Nihao" << endl;
}