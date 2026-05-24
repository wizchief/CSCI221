#include <iostream>
using namespace std;
int main (){
    int n = 4;
    if(n==0){
    cout << "Zero" << endl;
    } else if (n%2==0) {
    cout << "Even" << endl;
    } else {
        cout << "Odd" << endl;
    }
    for(int i=1; i<=5; i++){
        cout << i << endl;
    }
}