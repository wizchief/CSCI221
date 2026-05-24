/*
Author: Oche Tony Ali
Date: 4/10/26
Purpose: HW 16 Task List w/ Array
Citations: Lab 03 starter code and in class assignemnt queue starter code
*/

#include <iostream>
#include <string>
#include <fstream>
using namespace std;
#define MAX_SIZE 5

class Queue{
    private:
        int front;
        int back;
        int count;
        string arr[MAX_SIZE];
    
    public:
       Queue(){ //Initialize empty list!
            front = 0;
            count = 0;
            back = MAX_SIZE-1; //assumes you'll loop back when you use an index that exceeds the back
            for (int i=0; i< MAX_SIZE; i++){
                arr[i]=' ';
            }
        }
        bool isFull(){
            if(count == MAX_SIZE){
                return true;
            } else{
                return false;
            }
        }

        bool isEmpty(){
            if(count==0){
                return true;
            } else{
                return false;
            }
        }

        bool enqueue(string input){
            if(isFull()){
                return false;
            } else if (isEmpty()){ //checks if the list is empty
                back++;
                if(back>=MAX_SIZE){
                    back=0;
                }
                arr[back]=input;
			    count++;
                return true;
            } else { //functionally the same as the previous statement, seperated like this for backward consistency
                back++;
                if(back>=MAX_SIZE){
                    back=0;
                }
                arr[back]=input;
			    count++;
                return true;
            }
        }

        string dequeue(){
            if(isEmpty()){
                return 0;
            } else{
                string temp = arr[front];
                arr[front]=' ';
                front++;
                count--;
                return temp;
            }
        }

        int size(){ //returns the number of tasks currently on the linked list
            return count;
        }

        string head(){
            return arr[front];
        }

        void printArray(){
            for(int i=front,j=front; i<count+front; i++){
                cout << arr[j] << endl;
                j++;
                if(j>=MAX_SIZE){
                    j=0;
                }
            }
            cout << "Number of tasks:" << count <<endl;
        }
        void saveQueue(ofstream& savefile) {
            if (!(savefile.is_open())){
  		        cout << "No file is open. Returning to main program." << endl;
  		        return;
            } else{
                for(int i=front,j=front; i<count+front; i++){
                    savefile << arr[j] << endl;
                    j++;
                    if(j>=MAX_SIZE){
                        j=0;
                    }
                }
                return;
            }
        }

        void printMenu() {
	        cout << "Enter a number to indicate what you want to do: " << endl;
	        cout << "0 to quit" << endl;
	        cout << "1. Enqueue(): Add tasks to the task list the back of your task list" << endl;
            cout << "2. Dequeue(): To remove your oldest task from the task list" << endl;
            cout << "3. isEmpty(): Check if the task list is empty" << endl;
            cout << "4. isFull(): Check if the task list is full" << endl;
            cout << "5. size(): Count of the number of tasks in the task list" << endl;
            cout << "6. printArray(): Print all your tasks in order" << endl;
            cout << "7. front(): Print the task at the top of the list." << endl;
            cout << "8. saveQueue(). Save the task list to tasks.txt" << endl;
        }
};

int main() {
	Queue myTasks;
	string input;
    int option;

    string filename = "tasks.txt";
    ofstream savefile(filename);

	cout << "\nWelcome to the Task Manager Program!!\n";

    // menu system
	do {
		myTasks.printMenu();
        while (!(cin >> option)) { // get the number and will loop if not a number to handle errors
			cin.clear();           // clears the error
			cin.ignore();          // ignores what was entered
			cout << "Sorry, that was not a valid option.  Try again\n";
			myTasks.printMenu();
		}
		switch (option) {
			case 0:
				cout << "Thanks for using the Task Manager Program!" << endl;
				break;
			case 1:
                cout << "Enter an item to add to the task list: " << endl;
                cin.ignore();
                getline(cin,input);
                if (!(myTasks.enqueue(input))) cout << "Could not add.  Queue full." << endl;
                break;
            case 2:
                cout << "Removing your oldest task from the list: " << myTasks.dequeue() << endl;
                if (myTasks.isEmpty()) cout << "Congrats on completing your last task" << endl;
                break;
            case 3:
                if (myTasks.isEmpty())
                    cout << "The task list is empty" << endl;
                else
                    cout << "The task list is not empty" << endl;
                break;
            case 4:
                if (myTasks.isFull())
                    cout << "The task list is full" << endl;
                else
                    cout << "The task list is not full" << endl;
                break;
            case 5:
                cout << "The number of tasks in the task list are: " << myTasks.size() << endl;
                break;
            case 6:
                cout << "Printing all your tasks: " << endl;
                myTasks.printArray();
                break;
            case 7:
                cout << "The task at the top of your list is: " << endl;
                cout << myTasks.head() << endl;
	            break;
	        case 8:
		        cout << "Saving task list to " << filename << endl;
                if(!(savefile.is_open())){
                    savefile.open(filename);
                }
                if(savefile.is_open()){
                    myTasks.saveQueue(savefile);	
			        savefile.close();
                }
		        break;
            default:
                cout << "Please enter a valid option: " << endl;
        }

    } while (option != 0);
    savefile.close();
    return 0;
}
