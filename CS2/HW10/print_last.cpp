/*

Author: Oche Tony Ali
Purpose: HW10 Find Last
Date: 3/13/26
Citation: HW 9's Linked List

*/
#include <iostream>
#include <string>
using namespace std;


class Person {
    private:
        string name;
        Person * next;
    public:
        Person(){ // Default constructor
            name="no name";
            next=nullptr;
        }
        Person(string input){ //Inputed a string into constructor
            name=input;
            next = nullptr;
        }
        Person * getNext(){ //returns ptr in next of person instance
            return next;
        }
        void setNext(Person * next_person){ //sets the next_ptr of the person instance the method is applied to to point to the instance of person put into the parameter
            next = next_person;
        }
        string getPerson(){ //returns the name of the person
            return name;
        }
};

class PersonList{
    private:
        Person * first;
        int num_people;
    public:
        PersonList(){ //Initialize empty list!
            num_people=0;
            first=nullptr;
         }
        ~PersonList(){ //the deconstructor 
            Person * temp = first;
            Person * current = first;
            while (temp!=nullptr){ //loops until temp is nullptr (happens after hitting the head)
                current = temp->getNext(); //current becomes next item
                delete temp; //delete previous item
                temp = current; //update temp to be next item
            }
            first = nullptr;
        }

        int numPeople(){ //returns the number of people currently in the linked list
            return num_people;
        }

        bool addPerson(string name){
            Person * temp=new Person(name); //creates new instance of person and temporarily has temp point to it
            if (temp==nullptr){ //checks if node was succesfully created
                return false;
            } else if (num_people==0){ //checks if the list is empty
                first = temp;
				num_people++;
                return true;
            } else{
                Person * current = first;
                for(int i=1; i<num_people; i++){ //loops for the amount of items in the list which should bring current to the end
                    current = current->getNext(); //current becomes next item
                }
                current->setNext(temp);
			    num_people++;
                   return true;
            }
        }
        
        bool find(string name){
            Person * current = first;
            for(int i = 0; i<num_people; i++){
                if(current->getPerson()==name){
                    return true;
                }
            current = current->getNext();    
            }
            return false;
        }

        bool putFirst(string name){
            Person * current = first;
            Person * previous;
            Person * temp;
            for(int i = 0; i<num_people; i++){
                if(current->getPerson()==name){
                    temp = first;
                    first = current;
                    previous->setNext(current->getNext());
                    first->setNext(temp);
                    return true;
                }
            previous = current;
            current = current->getNext();    
            }
            
            return false;    
        }

        void printList(){
            Person * current = first;
            while(!(current==nullptr)){ //checks if current is a nullptr
                cout << current->getPerson() << endl; //prints person on seperate line
                current=current->getNext(); //moves current down the list
            }
            cout << "Number of people:" << num_people <<endl;
        }
        
        void printLast(){
            Person * current = first;
            while(!(current->getNext()==nullptr)){
                current=current->getNext();
            }
            cout << current->getPerson() << endl;
        }
        Person * printLastNode(Person * Node){
            if (Node->getNext()!=nullptr){
                Node = Node->getNext();
                printLastNode(Node);
            }else if(Node->getNext()==nullptr){
                cout << Node->getPerson() <<endl;
                return Node;
            }
                return 0;

        }

        void printLastRecursive(){
            printLastNode(first);
        }
};
int main(){
    PersonList people;
    people.addPerson("Bob");
    people.addPerson("Smith");
    people.addPerson("Clara");
    people.addPerson("Sue");
    people.addPerson("Joe");
    people.addPerson("Pablo");
    people.printLastRecursive();
}