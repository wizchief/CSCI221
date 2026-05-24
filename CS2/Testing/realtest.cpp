#include <vector>
#include <iostream>
using namespace std;
#define MAX 100

int main (){
    int array[] = {1,2,3};
    vector<int> v(array, array+3);
    for (auto i : v) cout << i << " ";
    return 0;
}