/*

Author: Oche Tony Ali
Date: 3/16/26
Revision: 3/16/16
Citation: Starter Code

*/

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

char convert(char c, int key){ //does the cypher
    int intc = c;

    if ((intc>96) && (intc<123)){ //does the lower case
        if ((intc+key) > 122){ //this does the wraps
            c = c-26;
        }
        c=c+key; //applies cypher
        return c;
    } else if((intc>64) && (intc<91)){ //does the upper case
        if ((intc+key) > 90){ //this does wraps
            c = c-26; 
        }
        c=c+key; //applies the cypher
        return c;
    }else{
       return c; //returns non alphabet characters
    } 
}

int main(int argc, char* argv[]){
    if (argc < 2) { //checks if two 2 inputs in command line for name of file
        cerr << "Missing file name. Sorry!" << endl;
        exit (1);
    }
    
    string filename = argv[1]; //pulls files name
    string encrypt = "encrypted_" + filename; //initialize name of output file

    ifstream inputfile; //creates variable in input class, opens file then checks if fail on next line
    inputfile.open(filename);
    if (inputfile.fail()){
        cerr << "Couldn't open" << filename << endl;
        exit (1);
    }

    ofstream outputfile; //creates varaible in output clas, creates/open file then checks if it fails to create
    outputfile.open(encrypt);
    if (outputfile.fail()){
        cerr << "Couldn't create" << encrypt << endl;
        exit (1);
    }
    
    int key;
    cout << "Please enter a positive integer for your key" << endl;
    cin>>key;
    while ((!(key>0)) || (key>25)){ 
        if(!(key>0)){
            cout << "Please enter a positive number" <<endl;
        } else if(key>25){
            cout << "Please don't try to break my code" << endl;
        }

        cin.clear(); //removes the error
        cin.ignore(); //ignores the rest of the characters in the stream
        cin >> key;
    }
    char temp;
    while (inputfile.get(temp)){
        cerr << temp << endl;
        outputfile << convert(temp, key); 
    }
    outputfile.close();
    inputfile.close();
    return 0;
}