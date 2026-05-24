
#include<iostream>
#include "queue.hpp"
#include <cstdlib>
#include <fstream>
#include <string>
using namespace std;



    Queue::Queue(){
        front =0;
        back = MAX_SIZE -1;
        count =0;
        for (int i=0; i<MAX_SIZE; i++){
            arr[i]='\0';
        }
    }

    bool Queue::enqueue(char* new_char){
        if (count == MAX_SIZE) {
            return false;
        }
        else {
            back = (back + 1) % MAX_SIZE;
            arr[back] = new_char;
            count++;
            return true;
        }
    }

    void Queue::printArray() {
      cout<< "Queue List: "<<endl;
      for ( int i=0; i< MAX_SIZE; i++){
        cout<< "The string: "<< arr[i] << " The index: " << i <<endl;

      }
  }

  char Queue::dequeue(){
        if (count == 0){
            cout<<"Error, Queue is empty"<<endl;
            return '\0' ;
        }
        else {
            char string2 = *arr[front];
            front = (front +1) % MAX_SIZE; 
            count--;
            return string2;
        }
    }
    bool Queue::isEmpty(){
      if (count ==0 ){
        return true;
      }
      else {
        return false;
      }
    }

    bool Queue::isFull(){
      if (count == MAX_SIZE){
        return true;
      }
      else {
        return false;
      } 
    }

    void Queue::saveQueue(ofstream& savefile) {
  	if (!(savefile.is_open()) ){
  		cout << "No file is open. Returning to main program." << endl;
  		return;
  	}
    for (int i = 0; i < count; i++){
        int index = (front + i) % MAX_SIZE;
        savefile << arr[index] << endl;
    }
  
  }
    int Queue::size (){
      return count;
    }

    char* Queue::head(){
      if (count==0){
        cout<<"Error, the Queue has no elements in it"<<endl;
        char* error = "\0";
        return error;
      }
      else {
      char* front_element = arr[front];
      return front_element;
    }

    }
    void Queue::printQueue() {
    if (count == 0) {
        cout << "Queue is empty " << endl;
        return;
    }

    cout << "Queue contents::" << endl;
    for (int i = 0; i < count; i++) {
        int index = (front + i) % MAX_SIZE;
        cout << i + 1 << ". " << arr[index] << endl;
    }
};