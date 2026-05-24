#ifndef _NODE_H_
#define _NODE_H_

// node.hpp for HW 18 ... holding integers

class Node {
    //defines integer data, and next as a pointer.
    private:
        int value; //data each node
        Node *next; //pointer to the next node

    public:
        Node(int initdata); 

        int getData(); 

        Node *getNext(); 

        void setData(int newData); 
        
        void setNext(Node *newnext); 
        
}; // end Node class


#endif
