/*
Author: Oche Tony Ali
Date: 4/8/26
Purpose: Converting base 10 to base 2 w/ array stack
Revision: None yet
Citation: HW15
*/

#include <iostream>
#include <string>
using namespace std;

class Node{
    private: 
        char bit;
        Node * next;
    public:
        Node(){
            bit=' ';
            next = nullptr;
        }
        Node (char data){
            bit = data;
            next = nullptr;
        }

        Node * getNext(){
            return next;
        }

        void setNext(Node * newnext){
            next = newnext;
        }

        char getData(){
            return bit;
        }
};
class Stack {
    private:
        int size; 
        Node * head; //keep track of top index
    
    public:
        Stack() {
            size = 0;
            head = nullptr;
        }

        ~Stack(){ //the deconstructor 
            Node * temp = head;
            Node * current = head;
            while (temp!=nullptr){ //loops until temp is nullptr (happens after hitting the head)
                current = temp->getNext(); //current becomes next item
                delete temp; //delete previous item
                temp = current; //update temp to be next item
            }
            head = nullptr;
            }

        bool addNode(char data){
                Node * temp=new Node(data); //creates new instance of task and temporarily has temp point to it
                if (temp==nullptr){ //checks if node was succesfully created
                    return false;
                } else if (size==0){ //checks if the list is empty
                    head = temp;
				    size++;
                    return true;
                } else{
                    temp->setNext(head); //newewst points to former head
                    head = temp; //newewst node becomes head 
				    size++;
                    return true;
                }
            }

        bool isEmpty(){
            if(size==0){
                return true;
            } else{
                return false;
            }
        }

        bool isFull(){
            Node * temp=new Node(); //creates new instance of task and temporarily has temp point to it
            if (temp==nullptr){ //checks if node was succesfully created
                return false;
            }
            delete temp;
            return true;
        }
        
        bool push(char data){
            addNode(data);
            return true;
        }

        char pop(){
            if (!(isEmpty())){
                Node * temp = head; //makes current first be pointed to by temp
                int tempdata = temp->getData();
                head = head->getNext(); //makes current first become the next of current first
                delete temp; //deletes old first
                temp = nullptr; //no idea why this is important (and this is from waaaay back) but I shan't go against the instructions
				size--; 
                return tempdata;
            } else{
                return -1;
            }
        }

        char top(){
            if (!(isEmpty())){
                return head->getData();
            } else{
                return 0;
            }
        }

        int amount(){
            return size;
        }

        void printarray(){
            Node * current = head;
            for(int i=0; i<size; i++){
                cout << current->getData() << endl;
                current=current->getNext(); //moves current down the list
            }
        }    
};

int main (){
    cout << "Please put in your equation into the buffer below so the program can check if your parenthesis are balanced" << endl;
    string equation;
    Stack * parenthesis = new Stack();
    int count = 0;
    getline(cin, equation);
    if(equation.size()==0){
        cout << "Please put something into the buffer before clicking enter" <<endl;
        return -1;
    }
    for(int i=0; i<equation.size(); i++){
        if(equation[i]=='('){
            parenthesis->push('(');
            count++;
        } else if (equation[i]==')'){
            if (parenthesis->isEmpty()){
                cout << equation << " is not balanced because you have too many backwards parenthesis" << endl;
                return -1;
            }
            parenthesis->pop();
        }
    }
    if(count==0){
        cout << equation << " does not contain parenthesis" << endl;
        return -1;
    }
    if (parenthesis->isEmpty()){
        cout << equation << " is balanced" << endl;
        return 0;
    } else{
        cout << equation << " is not balanced because you have too many forward parenthesis" <<endl;
        return -1;
    }
}