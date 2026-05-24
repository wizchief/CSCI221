/*
Author: Oche Tony Ali
Date: 3/25/26
Purpose: Converting base 10 to base 2 w/ array stack
Revision: None yet
Citation: HW14
*/

#include <iostream>
#include <string>
#define MAX 16
using namespace std;

class Node{
    private: 
        int bit;
        Node * next;
    public:
        Node(){
            int bit=0;
            Node * next = nullptr;
        }
        Node (int data){
            bit = data;
            Node * next = nullptr;
        }

        Node * getNext(){
            return next;
        }

        void setNext(Node * newnext){
            next = newnext;
        }

        int getData(){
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

        bool addNode(int data){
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
                return false;
            } else{
                return true;
            }
        }
        
        bool push(int data){
            size++;
            addNode(data);
            return true;
        }

        int pop(){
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

        int top(){
            if (!(isEmpty())){
                return head->getData();
            } else{
                return 0;
            }
        }

        int num_ele(){
            return size;
        }

        void printarray(){
            Node * current = head;
            for(int i=0; i<size; i++){
                cout << current->getData() << endl;
                current=current->getNext(); //moves current down the list
            }
        }
        
        string binary(int base10){
            string base2 = "";
            for (int i = 0; i<16; i++){
                int remainder = base10 % 2;
                push(remainder);
                base10 = base10/2;
            }
            Node * current = head;
            for (int i=16; i>0; i--){
                base2.append(to_string(current->getData()));
                current=current->getNext();
            }
            return base2;
        }
};

int main (){
    int base10=0;
    cout << "Please put a number in between 0-32,768" << endl;
    cin >> base10;
    if (cin.fail() || !(base10>=0 && base10<=32768)){
        cout << "Please put a NUMBER WITHIN the range next time you run this code" << endl;
        return -1;
    } else {
        Stack * list = new Stack;
        cout << "This is your number original number, " << base10 << ", and this is your number in binary " << list->binary(base10) << endl;
        return 0;
    }
}