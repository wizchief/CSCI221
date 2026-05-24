/* HW 17:  classic queue linked list implementation

	Author: Barbara Z. Johnson, faculty of St. Olaf College, and <your name>
	Date: October 24, 2024
	Revised <new data>
	
	NOTE: this uses a separate file for the Node class!

*/

#include <iostream>
#include "node.hpp"

using namespace std;


// Queue class
class Queue {
private:
    Node* head;
    Node* tail;
    
public:
    Queue() {
        head=nullptr;
        tail=nullptr;
    }

    ~Queue() {
        Node * temp = head;
        Node * current = tail;
        while (temp!=nullptr){ //loops until temp is nullptr (happens after hitting the head)
            current = temp->getNext(); //current becomes next item
            delete temp; //delete previous item
            temp = current; //update temp to be next item
        }
        head = nullptr;
    }
        
    bool isEmpty() {
        if(head==nullptr){
            return true;
        }
		return false; 
    }
    
    // you will need to create a new Node (see the node class in a separate file and use
    // the Node constructor just as we did when both classes were in the same file)
    void enqueue(int val) {
        Node * temp=new Node(val); //creates new instance of task and temporarily has temp point to it
        if (temp==nullptr){ //checks if node was succesfully created
            return;
        } else if (isEmpty()){ //checks if the list is empty
             head = temp;
             tail = temp;
            return;
        } else{
            tail->setNext(temp);
            tail = temp;
            return;
        }  
    }
    
    int dequeue() {
        if (isEmpty()){
            cout << "Could not dequeue. Queue was empty :(" <<endl;
            return 0;
        }
        int temp = head->getData();
        Node * temporary = head;
        head = head->getNext();
        delete temporary;
        return temp;  // default to silence the compiler warning.  REPLACE WITH YOUR CODE
    }

    int front() {
        if(isEmpty()){
            return 0;
        }
    	return head->getData(); // default to silence the compiler warning.  REPLACE WITH YOUR CODE
    }
    
    // error message if the queue is empty
    // otherwise, print the whole queue from head to tail
    void printQueue() {
        if(isEmpty()){
            cout << "Cannot print. Queue is empty :(" << endl;
            return;
        }

        Node * current = head;
        while(!(current==nullptr)){
            cout << current->getData() << endl;
            current = current->getNext();
        }
        return;
    }
};


int main() {

    // Testing queue
    Queue q;
    q.enqueue(5);
    q.enqueue(10);
    q.enqueue(15);
    cout << "The queue after 3 additions: " << endl;
    q.printQueue();
    cout << "The front is: " << q.front() << endl;
    
    cout << q.dequeue() << endl;
    cout << q.dequeue() << endl;
    cout << q.dequeue() << endl;
    
    q.enqueue(20);
    cout << "The queue after adding 20: " << endl;
    q.printQueue();
    
    cout << q.dequeue() << endl;
    cout << q.dequeue() << endl;  // should print an error about the empty queue
    q.printQueue();
    
    return 0;
}
