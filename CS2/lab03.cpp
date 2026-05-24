/*
Author: Oche Tony Ali
Date: 3/9/26
Purpose: Lab 03 Task List w/ Linked List
Citations: The starter code
*/
#include <iostream>
#include <string>
using namespace std;

class Task {
    private:
        string descript;
        Task * next;
    public:
        Task(){ // Default constructor
            descript="none";
            next=nullptr;
        }
        Task(string todo){ //Inputed a string into constructor
            descript=todo;
            next = nullptr;
        }
        Task * getNext(){ //returns ptr in next of task instance
            return next;
        }
        void setNext(Task * next_task){ //sets the next_ptr of the task instance the method is applied to to point to the instance of task put into the parameter
            next = next_task;
        }
        string getTask(){ //returns the description of the task
            return descript;
        }
};

    class TaskList{
        private:
            Task * first;
            int num_tasks;
        public:
            TaskList(){ //Initialize empty list!
                num_tasks=0;
                first=nullptr;
            }
            ~TaskList(){ //the deconstructor 
                Task * temp = first;
                Task * current = first;
                while (temp!=nullptr){ //loops until temp is nullptr (happens after hitting the head)
                    current = temp->getNext(); //current becomes next item
                    delete temp; //delete previous item
                    temp = current; //update temp to be next item
                }
                first = nullptr;
            }

            int numTask(){ //returns the number of tasks currently on the linked list
                return num_tasks;
            }

            bool addTask(string task){
                Task * temp=new Task(task); //creates new instance of task and temporarily has temp point to it
                if (temp==nullptr){ //checks if node was succesfully created
                    return false;
                } else if (num_tasks==0){ //checks if the list is empty
                    first = temp;
				    num_tasks++;
                    return true;
                } else{
                    Task * current = first;
                    for(int i=1; i<num_tasks; i++){ //loops for the amount of items in the list which should bring current to the end
                        current = current->getNext(); //current becomes next item
                    }
                    current->setNext(temp);
				    num_tasks++;
                    return true;
                }
            }

            bool completeTask(){
                if (num_tasks==0){ //checks if the list is empty
                    return false;
                } else{
                    Task * temp = first; //makes current first be pointed to by temp
                    first = first->getNext(); //makes current first become the next of current first
                    delete temp; //deletes old first
                    temp = nullptr; //no idea why this is important but I shan't go against the instructions
				    num_tasks--; //decrements num_tasks
                    return true;
                }
            }

            void printList(){
                Task * current = first;
                while(!(current==nullptr)){ //checks if current is a nullptr
                    cout << current->getTask() << endl; //prints task on seperate line
                    current=current->getNext(); //moves current down the list
                }
                cout << "Number of tasks:" << num_tasks <<endl;
            }
    };
void printMenu() {
	cout << "Enter a number to indicate what you want to do: " << endl;
	cout << "0 to quit" << endl;
	cout << "1 to add a task" << endl;
	cout << "2 to remove the first task on the list" << endl;
	cout << "3 to print the list" << endl;
}

int main() {
	TaskList myTasks;
	int option = 0;
    string input;
	cout << "\nWelcome to the Task Manager Program!!\n";

    // menu system
	do {
		printMenu();
		// this is an efficient way to ensure that the user enters a valid number
		while (!(cin >> option)) { // get the number and will loop if not a number to handle errors
			cin.clear();           // clears the error
			cin.ignore();          // ignores what was entered
			cout << "Sorry, that was not a valid option.  Try again\n";
			printMenu();
		}

		switch (option) {
			case 0:
				cout << "Thanks for using the Task Manager Program!" << endl;
				break;
			case 1: 
				cout << "Adding a task ...\n" << endl;
				cin.ignore();
                getline(cin,input);
                myTasks.addTask(input);
				break;
			case 2:
				cout << "Removing the first task on the list" << endl;
				myTasks.completeTask();
				break;
			case 3:
				cout << "Printing the list of tasks" << endl;
				myTasks.printList();
				break;
			default:
				cout << "That is not a valid option" << endl;
				break;
		}  // end switch
	
	} while (option != 0);   // leaving the conditional evaluation for clarity

	return 0; 
}


