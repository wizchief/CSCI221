#include <iostream>
#include <string>
using namespace std;
int average (int x, int y[]){
    int ytotal = 0;
    for (int i=0;i<x;i++){
        ytotal = ytotal + y[i];
    };
    int z = ytotal/x;
    return z;
}

void timesTwo(int num_arr[], int size) {

	for (int i = 0; i < size; i++) {
		num_arr[i] = num_arr[i] * 2;
	}
}

int main (){
    int length = 4;
    int list[]={1,2,3,100};
    cout << average(length, list) <<endl;
    int the_array[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
	
	timesTwo(the_array, 10);
	
	for (int i = 0; i < 10; i++) {
		cout << the_array[i] << endl;
    }
    char arr3[] = "yes, ok.";
    cout << arr3 << endl;
    cout << (arr3 + 5) << endl;
    string love = "I love";
    string CS = "computer science";
    string statement = love + CS;
    love[4] = 105;
    statement.append("!"); 
}
