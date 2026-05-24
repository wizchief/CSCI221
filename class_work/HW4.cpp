#include <iostream>
using namespace std;
int even (int x){
    if (!(x&1)){
        cout << "even" << endl;
    } else {
        cout << "odd" <<endl;
        }
    }
int main (){
    int x = 5;
    even(x);
}