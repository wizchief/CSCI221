/*
Author: Oche Tony Ali
Date: 4/15/26
Purpose: cpp side of stack file
*/
#include <iostream>
#include "stack.hpp"

using namespace std;

        Stack::Stack() {//creates empty stack
                size = 0;
                top_i = -1;
                for (int i = 0; i < 50; i++){
                    stackArray[i] = ' ';
                }
        }

        bool Stack::isEmpty() { //checks if empty (0 false 1 true)
                if(size==0){
                        return true;
                } else{
                        return false;
                }
        }

        bool Stack::isFull() { //checks if full (0 false 1 true)
                if (size==50){
                        return true;
                } else{
                        return false;
                }
        }

        bool Stack::push(char input){//push etc of value onto stack
                if (!(isFull())){
                        top_i++;
                        size++;
                        stackArray[top_i]=input;
                        return true;
                } else{
                        return false;
            }
        }

        char Stack::pop(){ //takes of top value and returns that value
                if (!(isEmpty())){
                        char temp = stackArray[top_i];
                        stackArray[top_i]=' ';
                        top_i--;
                        size--;
                        return temp;
                } else{
                        return ' ';
            }
        }

        char Stack::top(){ //returns top value without changing it
                if (!(isEmpty())){
                        return stackArray[top_i];
                } else{
                        return ' ';
            }

        }

        int Stack::count(){ //gives you size of stack
                return size;
        }

        void Stack::print(){
                if (size==0){
                        return;
                }
                for(int i=0; i<size; i++){
                        cout << stackArray[i] << endl;
                }
                return;
        }