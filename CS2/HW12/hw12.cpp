/*
Author: Oche Tony Ali
Date: 3/20/26
Revision: None
Citation: Class slides
*/
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;
#define MAX 100
class Sort {
    private:
        int array[MAX];
        int assign= 0;
        int comparison = 0;
    public:      
        Sort(){ //inefficient lists for sorts
            for (int i=0, j=MAX; i<MAX; i++, j--){
            array[i]=j;
            }
            int assign = 0;
            int comparison = 0;
        }
        void bubblesort(){
            for (int i = 0, temp = 0; i < MAX - 1; i++){  // this loops max times
		        for (int j = 0; j < MAX-i-1; j++, comparison++){  // this loop goes down the array one element each time (starting at max)
			        if (array[j] > array[j + 1] && (assign += 3)) { // does the swaps when next index is larger than previous
				        temp = array[j];
				        array[j] = array[j + 1];
				        array[j + 1] = temp;
                    }
                }
            }
        cout << "Bubble sort completed. " << comparison << " comparisons made and " << assign << " completed" << endl;
    }    
        void insertionsort(){
            vector <int> arr(array, array + MAX);
            int current;
            int pos;

            for (int i = 1; i < arr.size(); i++) { //this for loop moves down the vector starting from 2nd term
                current = arr[i]; //temp saves compared value
                pos = i; //pos gets modified when assigning so we need to copy it
                while (++comparison && pos > 0 && arr[pos - 1] > current) { //this where comparisons happen in the while is where swaps happen
                    arr[pos] = arr[pos-1]; //previous gets copied to top of list
                    assign++;
                    pos--; //so the loop can be run again down the array
                }
                arr[pos] = current;
                assign++;
            }

            copy(arr.begin(), arr.end(), array);
            cout << "Insertion sort completed. " << comparison << " comparisons made and " << assign << " completed" << endl;
        }
        void aprint(){
            cout << "This many comparisons have been made to the array below: " << comparison << " and this many assigns to the array: " << assign << endl;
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
   
};


int main(){
    Sort * bubble = new Sort();
    Sort * insertion  = new Sort();
    bubble->aprint();
    bubble->bubblesort();
    bubble->aprint();   
    insertion->insertionsort();
    insertion->aprint();
}