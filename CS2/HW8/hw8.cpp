/*

	HW 8. The linked list of things in my closet!
	
	Author: Oche Tony Ali
	Date: March 4, 2026
	
	Citations: Professor Johnson's Starter Code, the runescape academy text for adding method and the in class assignment for removing method
	Plus my friends for giving me items that were in my closet


*/

#include <iostream>
#include <string>

using namespace std;

class Node {
	private:
		string item;
		int amount;
		Node * next;
	
	public:
		Node(string descrip, int num){
			item = descrip;
			amount = num;
			next = nullptr; 
		}
		
		Node * getNext(){
			return next;
		}
		
		void setNext(Node * item){
			next = item;
		}		

		string getItem(){
			return item;
		}
		
		void display(){
			cout << "I have " << amount << " " << item << " in my closet." << endl;
		}
};

class LinkedList{	
	private:
		Node * first;
		int count;
	
	public:
		LinkedList(){
			first = nullptr;
			count = 0;
		}
		
		void printList(){
			if (first == nullptr)
				return;               
				
			Node * current = first;
			while (current!=nullptr) {
				current->display();
				current = current->getNext();
			}
		}

		bool addItem(string descrip, int amount){
			Node * temp = new Node(descrip, amount);
			if (temp==nullptr){
				return false;
			} if (count==0){
				first = temp;
				count++;
			} else if (count!=0){
				temp->setNext(first);
				first=temp;
				count++;
			}
			return true;
		}

		bool removeItem(string descrip){
			Node * prev =nullptr;
			Node * current=first;
			if (count==0){
				return false;
			} else{
				while((current->getNext()!=nullptr) && (current->getItem()!=descrip)){
					prev = current;
					current = current->getNext();
				}
				if(current->getItem()==descrip){
					if (current==first){
						first=current->getNext();
					} else{
						prev->setNext(current->getNext());
					}
					delete current;
					count--;
					return true;
				} else {
					return false;
				}
			}
		}
};


int main() {
	LinkedList closet;
	closet.printList();
	// adding 4 items
	cout << "Here is everything in my closet" <<endl;
	closet.addItem("Clear Tubes",7);
	closet.addItem("Unmatched White Socks", 12);
	closet.addItem("Blazers", 9);
	closet.addItem("Stripped Shirts", 5);
	closet.printList();
	//removing head
	cout << "Now for my closet list w/o stripped shirts because I sold them all" <<endl;
	closet.removeItem("Stripped Shirts");
	closet.printList();
	//removing tail
	cout << "Now for my closet list w/o clear tubes because I realized I don't actually have those in there" <<endl;
	closet.removeItem("Clear Tubes");
	closet.printList();
	return 0;
}