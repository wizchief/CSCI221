/*
Author: Oche Tony Ali
Date: 3/11/26
Purpose: Array integer search
Citations: None
*/
#include <iostream>
using namespace std;

#define MAX 23

int find(int arr[], int item){ //finds the EARLIEST instance of the specified integer, returning its index
    for(int i = 0; i<MAX; i++){
        if(arr[i]==item){
            return i;
        }
    }
    return -1;
}
int main(){
    int array[MAX]={2,4,5,7,2,10,5,8,12,4,7,9,0,13,27};
    int positive = find(array, 12); //in array
    int negative = find(array, -5); //not in array
    cout << positive << endl;
    cout << negative << endl;
}
