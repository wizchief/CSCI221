/*
Author: Oche Tony Ali
Date: 3/25/26
Purpose: Converting base 10 to base 2 w/ array stack
Revision: None yet
Citation: In class assignment 20
*/

#include <iostream>
#include <string>
#define MAX 16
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
        
        bool push(int item){
            if (!(isFull())){
                top_i++;
                size++;
                stackArray[top_i]=item;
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

        int num_ele(){
            return size;
        }

        void printarray(){
            for(int i=0; i<MAX; i++){
                cout << stackArray[i] <<endl;
            }
        }
        string binary(int base10){
            string base2 = "";
            for (int i = 0; i<MAX; i++){
                int remainder = base10 % 2;
                push(remainder);
                base10 = base10/2;
            }
            for (int i=MAX; i>0; i--){
                base2.append(to_string(stackArray[i-1]));
            }
            return base2;
        }
};

int main (){
    int base10=0;
    cout << "Please put a number in between 0-32,768" << endl;
    cin >> base10;
    if (base10>=0 && base10<=32768){
        Stack * list = new Stack;
        cout << "This is your number original number " << base10 << " and this is your number in binary " << list->binary(base10) << endl;
        return 0;
    } else{
        cout << "Please put a number WITHIN THE RANGE next time you run this code :)" << endl;
        return -1;
    }
}