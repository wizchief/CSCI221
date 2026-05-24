
/*
	Author: Hemen Belete
	Date: April 15, 2026
	
	
Queue for lab 07. ( using array implementation)
	
*/
#include <iostream>
#include <fstream>
#include <string>
#ifndef _queue_
#define _queue_




#define MAX_SIZE 50

class Queue{
    private:
    int front;
    int back;
    int count;
    char* arr[MAX_SIZE];

    public:
    Queue();

    bool enqueue(char* new_string);

    void printArray();

    char dequeue();

    bool isEmpty();

    bool isFull();

    void saveQueue(std::ofstream& savefile) ;
    int size ();
    char* head ();

    void printQueue() ;
};
#endif