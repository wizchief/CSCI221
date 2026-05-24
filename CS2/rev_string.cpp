/*

Author: Oche Tony Ali
Purpose: HW10 recursion
Date: 3/13/26
Citation: None

*/

#include <iostream>
#include <string>
using namespace std;

string reverse(string thing){
    if (thing.size()==0){
        return thing;
    } else{
        char new_letter = thing[thing.size()-1];
        thing.erase(thing.size()-1, thing.size());
        return new_letter + reverse(thing);
    }

};

int main(){
    string phrase="joe mama";
    cout << phrase << endl;
    cout << reverse(phrase) <<endl;
}
