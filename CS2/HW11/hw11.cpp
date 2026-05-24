#include <iostream>
#include <iomanip>
using namespace std;
#define MAX 100
void aprint(int array[]){
    for (int i = 0; i<MAX; i++){
            cout << setw(5) << array[i];
        if((i+1)%20==0){
            cout << endl;
        }
    }
    if (!(MAX%20==0)){
        cout << endl;
    }
}

void bubblesort(int array[]){
    int count = 0;
    for (int i = 0, temp = 0; i < MAX - 1; i++){  // this loops max times
		for (int j = 0; j < MAX-i-1; j++, count++){  // this loop goes down the array one element each time (starting at max)
			if (array[j] > array[j + 1]) { // does the swaps when next index is larger than previous
				temp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = temp;
            }
        }
    }
    cout << "Sort completed. " << count << " comparisons made." << endl;
}

int main(){
    int list[MAX];
    for (int i=0, j=MAX; i<MAX; i++, j--){
        list[i]=j;
    }
    aprint(list);
    bubblesort(list);
    aprint(list);
    
}