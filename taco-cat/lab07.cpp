/*
Author of Queue cpp and hpp files: Hemen Belete
Author of Stack cpp and hpp files + Makefile: Tony Ali
Author of hw17 cpp file: Luke Latino

4/15/2026

Implementation of Stack and Queue class to check if an input word is a palindrome or not.

*/

#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
#include "stack.hpp"
#include "queue.hpp"

using namespace std;

bool isPalindrome(string word);
string cleanWord(string word);

int main(int argc, char* argv[]){
    if(argc < 2){
        cout << "Please include file name in command line." << endl;
        return -1;
    }
    
    string filename = argv[1];
    ifstream input;
    input.open(filename);

    while(input.fail()){
        input.clear();
        cout << "Error with file name. Please input a valid file." << endl;
        getline(cin, filename);
        input.open(filename);
    }

    string test = "";
    while(getline(input, test)){
        string result = "";
        string cleanedWord = cleanWord(test);
        if (cleanedWord.length() == 0){
            result = " is not a valid input :(";
        } else if(isPalindrome(cleanedWord)){
            result = " is a palindrome!";
        } else {
            result = " is not a palindrome :(";
        }

        cout << "The input: " << test << result << endl;
    }

    if(input.is_open()){
        input.close();
    }

    return 0;
}

string cleanWord(string word){
    string result = "";

    for(int i = 0; i < (int) word.size(); i++){
        if(word[i] <= 'z' && word[i] >= 'a'){
            result += (char) toupper(word[i]);
        } else if (word[i] <= 'Z' && word[i] >= 'A'){
            result += word[i];
        }
    }

    return result;
}

bool isPalindrome(string word){
    Stack stack = Stack();
    Queue queue = Queue();

    for(int i = 0; i < (int) word.length(); i++){
        stack.push(word[i]);
        queue.enqueue(word[i]);
    }

    for(int i = 0; i < stack.count(); i++){
        if(stack.pop() != queue.dequeue()){
            return false;
        }
    }

    return true;
}