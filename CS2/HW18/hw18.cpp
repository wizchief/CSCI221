/*

	Author: Oche Tony Ali
	Date: April 20th 2026
	Citation: WK9 Starter Code

*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#define SIZE 31          // hash table sizes are often prime numbers to attempt to avoid collisions
using namespace std;

struct Student { // define a struct to use in creating variables and hashing
	string informal_name;
	string surname;
	int ID_num;
	string email;
};


// it is OK to send in the student variable and not a pointer to it because we are not changing the values and the structure is small (kept this note for my own future reference)
int calc_hashsquare(Student stu){ //this uses the middle squaring method
	int value = 0;
    vector<int> square = {};
	unsigned int temp = stu.ID_num*stu.ID_num;
    for(unsigned int i = temp; i>0; i=i/10){
        square.push_back(i%10);
    }
    value = square.at(((square.size()/2)-1)) + 10*square.at((square.size()/2));
	return value%31;
}

int calc_hashfold(Student stu){ //this uses the folding method
    int value = 0;
	vector<int> fold = {};
    int temp = stu.ID_num;
	int amount = 0;
    for(int i = temp; i>0; i=i/10){
        fold.push_back(i%10);
		amount++;
    }

    for(int i=0; i<amount; i++){
		if(i%2==0){
			value = value + fold.at(i);
		}
		if(i%2==1){
			value = value + 10*fold.at(i);
		}
	}
    return value%31;
}

int main(int argc, char * argv[]) {
	int count = 0;   // the number of student records read and processed
	
    ifstream infile;  
	if (argc < 2) { //error checks for missing name
		cerr << "Missing file name.  Usage: ./hash_function_trials <inputfile>" << endl;
		exit(1);   // minor error
	}
	
	infile.open(argv[1]);
	if (!infile.is_open()) { //error checks for name
		cerr << "Could not open " << argv[1] << endl;
		exit(1);
	}
	
	
	int num_placements[SIZE] = {0}; // create a table that will track the number of times an object would have been placed in that location
    int num_placements2[SIZE] = {0}; //this is for fold

	// read data from the file in a while loop ... read each line and parse the line into pieces
	string line;
	while (getline(infile, line)) {   // while there are lines to read from the file
//		cout << line << endl;           // confirming the input
		
		vector<string> stu_string;      // will hold parts of the student record as strings
		stringstream ss(line);          // create the string stream from the input string
		string piece;					// each piece of the student record as a string
		
		while (getline(ss, piece, ',')) {		//  break the line into substrings & save in vector
			stu_string.push_back(piece);
		}
		
		// probably should do error checking if there were not 4 pieces on that line
		if (stu_string.size() < 4) {
			cerr << "Bad input line.  Skipping" << endl;
			continue;
		}
		
/*		
		
		cout << "Component pieces" << endl;  // testing
		for (int i = 0; i < 4; i++) {
			cout << stu_string[i] << endl;
		
		}
		
*/
		
		// create a variable from the input line
		 Student stu;
		 stu.informal_name = stu_string[0];
		 stu.surname = stu_string[1];
		 stu.ID_num = stoi(stu_string[2]);
		 stu.email = stu_string[3];
		
		
		// hash based on one or more fields of the class
		// CALL YOUR FUNCTION HERE
		int result = calc_hashsquare(stu);
        int result2 = calc_hashfold(stu);

		
		num_placements[result]++;
        num_placements2[result2]++;
		// increment the value in the table for each time the hash would result in placement there
		count++;
	
    }  // while reading lines from the file
    
    cout << "Number of lines processed: " << count << endl;

	// if the file was opened, close it
	if (infile.is_open()) {
		infile.close();
	}
	

	
	// report 
	cout << "The count for each hash index in the middle square hash: " << endl;
	for (int i = 0; i < SIZE; i++) {
		printf("Index %2d, number of insertions: %d\n", i, num_placements[i]);
	}

	cout << "The count for each hash index in the folding hash: " << endl;
	for (int i = 0; i < SIZE; i++) {
		printf("Index %2d, number of insertions: %d\n", i, num_placements2[i]);
	}
	


	return 0;
}