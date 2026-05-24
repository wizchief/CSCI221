/*
Author: Oche Tony Ali
Date: 3/25/26
Purpose: Converting base 10 to base 2 w/ array stack
Revision: None yet
Citation: In class assignment 20
*/

#include <iostream>
#include <string>
#define MAX 50
using namespace std;

class Stack {
    private:
        int size; 
        int top_i; //keep track of top index
        int stackArray[MAX];
    
    public:
        Stack() {
            size = 0;
            top_i = -1;
            for (int i = 0; i < MAX; i++){
                    stackArray[i] = 0;
            }
        }

        bool isEmpty(){
            if(size==0){
                return false;
            } else{
                return true;
            }
        }

        bool isFull(){
            if (size==MAX){
                return true;
            } else{
                return false;
            }
        }
        
        bool push(int input){
            if (!(isFull())){
                top_i++;
                size++;
                stackArray[top_i]=input;
                return true;
            } else{
                return false;
            }
        }

        int pop(){
            if (!(isEmpty())){
                int temp = stackArray[top_i];
                stackArray[top_i]=0;
                top_i--;
                size--;
                return temp;
            } else{
                return 0;
            }
        }

        int top(){
            if (!(isEmpty())){
                return stackArray[top_i];
            } else{
                return 0;
            }
        }

        int count(){
            return size;
        }
};