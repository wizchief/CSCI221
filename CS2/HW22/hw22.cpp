// the main program for the BST homework program that will demonstrate the order of
// complexity for the find() method.

/*
	Author: Barbara Z. Johnson and <your name here>
	Date: July 2025
	Revised:

*/

#include <iostream>
#include <cstdlib>
#include "bst.hpp"

#define MAX_VAL 300

	
int main() {
	BST t15;
	BST t31;
	BST t63;
	BST t127;
	BST t255;
	int storage;
	srand(time(0));
	for(int i=0; i<255; i++){
		storage=rand()%301;
		if(i<15){
			t15.insert(storage);
		}
		if(i<31){
			t31.insert(storage);
		}
		if(i<63){
			t63.insert(storage);
		}
		if(i<127){
			t127.insert(storage);
		}
			t255.insert(storage);
	}
	int remove_nodes[5]={};
	for (int i = 0; i<5; i++){
		remove_nodes[i]=rand()%301;
		t15.remove(remove_nodes[i]);
		t31.remove(remove_nodes[i]);
		t63.remove(remove_nodes[i]);
		t127.remove(remove_nodes[i]);
		t255.remove(remove_nodes[i]);
	}
	int count = 0;
	for (int i=0; i<5; i++){
		t15.find(remove_nodes[i], count);
		cout << "Visited " << count << " for a value that was not located in a tree with 15 nodes." <<endl;
		t31.find(remove_nodes[i], count);
		cout << "Visited " << count << " for a value that was not located in a tree with 31 nodes." <<endl;
		t63.find(remove_nodes[i], count);
		cout << "Visited " << count << " for a value that was not located in a tree with 63 nodes." <<endl;
		t127.find(remove_nodes[i], count);
		cout << "Visited " << count << " for a value that was not located in a tree with 127 nodes." <<endl;
		t255.find(remove_nodes[i], count);
		cout << "Visited " << count << " for a value that was not located in a tree with 255 nodes." <<endl;
	}
	return 0; 
}