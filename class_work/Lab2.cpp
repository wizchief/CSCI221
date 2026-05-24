/*
    Author: Oche Tony Ali :)
    Purpose: Anagram Detection Program (for lab 2)
    Date: 2/26/26
    Cite: my friends; for proving me not-anagrams that made me realize the code didn't actually work
*/
#include <iostream>
#include <string>
#include <cctype>
using namespace std;
int anagram (string a, string b){
    int checker[26]={0};
    char temp;
    int temp2;
    int temp3=0;
    for(int i=0; i<a.size(); i++)
        if (isalpha(a[i])){
           temp = tolower(a[i]);
           temp2 = (temp - 97);
           checker[temp2]++;
        }
    for(int i=0; i<b.size(); i++)
        if (isalpha(b[i])){
           temp = tolower(b[i]);
           temp2 = (temp - 97);
           checker[temp2]--;
        }
    for(int i=0; i<26; i++){
        if (!(checker[i]==0)){
            temp3++;
        }
    }
    return temp3;
}  
int main(){
    cout << "Yo yo yo. Welcome to my anagram tester (it's imperative you call it an 'anagram tester'). As you might know, anagrams are words (or phrases) that share the same letters in so far as that you could rearrange the letters in one of the anagrams and spell out the others. This cool code asks you to put in words or phrases then prints out whether or not they were anagrams. Oh wait look, I think the code is already asking you to give it a potential-anagram in the next line! (note that only letters in the alphabet are checked for anagranability)" << endl;
    string a;
    string b;
    cout << "Please put in a word/phrase for the anagram tester" << endl;
    getline(cin, a);
    cout << "Please put in another word/phrase the anagram tester" << endl;
    getline(cin, b);
    if (anagram (a,b)==0){
        cout << "Your words/phrases '" << a << "' and '" << b << "' were anagrams." <<endl;
    } else {
        cout << "Your words/phrases '" << a << "' and '" << b << "' weren't anagrams." <<endl;
    }
}

