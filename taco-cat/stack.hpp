/*
Author: Oche Tony Ali
Date: 4/15/26
Purpose: hpp side of stack file
*/
#ifndef _STACK_H_
#define _STACK_H_

// node.hpp for HW 18 ... holding integers

class Stack {
    //defines integer data, and next as a pointer.
    private:
        int size; 
        int top_i; //keep track of top index
        char stackArray[50];

    public:
        Stack(); //creates empty stack

        bool isEmpty(); //checks if empty (0 true 1 false)

        bool isFull(); //checks if full (0 true 1 false)

        bool push(char input); //push etc of value onto stack
        
        char pop(); //takes of top value and returns that value

        char top(); //returns top value without changing it

        int count(); //gives you size of stack

        void print(); //prints current list
        
};


#endif