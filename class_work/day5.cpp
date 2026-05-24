/*
Oche Tony Ali :)
2/16/2026
Last revision (same date)
Created for in class assignment day 5
*/
#include <iostream>
using namespace std;
//Macros and Constants (nothing)
//Main Program
int main(){
int num = 0;
int amnt = 1;
cin >> amnt;
while (!(cin>>amnt)){
    cout << "Please enter an integer or not zero";
    cin.clear(); //removes the error
    cin.ignore(); //ignores the rest of the characters in the stream
    cin >> amnt;
}   
cout << amnt << endl;
for (int i=0; i<=amnt; i++){
    cout << num;
    if (num%3==0){
        cout << "fizz";
    }
    if (num%5==0){
        cout << "buzz";
    }
    //if (num%5==0 && num%3==0){
    //    cout << "fizzbuzz";
    //}    If I wanted to do something other than fizzbuzz as the true statement; bring back != to the conditions
    cout << endl;
    num++;
    }
return 0;
}
