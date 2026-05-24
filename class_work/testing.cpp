#include <iostream>
using namespace std;
int main (){
    int x = 3;
    int y = 0;
    int z = 0;
    y=x++;
    z=++x;
    cout << x << " " << y << " " << z << endl;
}