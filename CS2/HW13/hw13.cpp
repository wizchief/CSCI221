/*
Author: Oche Tony Ali
Date: 3/23/26
Revision: None
Citation: Textbook (for merge) + Slides (as reference for where to put assign/comparisons) + HW12
*/
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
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
        void mergesort(){
            vector <int> arr(array, array + MAX);
            arr = mergesort(arr);
            int ideal = arr.size()*log(arr.size());
            copy(arr.begin(), arr.end(), array);
            cout << "Merge sort completed. " << comparison << " comparisons made and " << assign << " completed. This is the amount of comparisons that should've been made " << ideal << endl;

        }
        vector<int> mergesort(vector<int> arr){
            if (arr.size()>1) { //checks to when to stop calling spliting and to return to continue onto sorting
                int mid = arr.size()/2;
                vector <int> lefthalf(arr.begin(), arr.begin()+mid); //this line and next splits
                assign += lefthalf.size();
                vector <int> righthalf(arr.begin()+mid, arr.end());
                assign += righthalf.size();

                lefthalf = mergesort(lefthalf); //recursion for left half
                righthalf = mergesort(righthalf); //recursion for right half

                //it needs to return the two lines above to get to the sorting section of the code (which it'll do when it does a recursion and fails size>1)

                int i = 0; // these two ints helps keep track if any big nums left over and how far in
                int j = 0;
                int k = 0; //keeps track of index of overall vector
                while (i<lefthalf.size() && j<righthalf.size()){
                    if(comparison++ && lefthalf[i]<righthalf[j]){
                        arr[k]=lefthalf[i];
                        i++;
                        assign++;
                    } else {
                        arr[k]=righthalf[j];
                        j++;
                        assign++;
                    }
                    k++;
                }
                while(i<lefthalf.size()){ //this and the right half version assume that all remaining numbers are larger than the current merged array and add them at the end until we've gone through all the numbers
                    arr[k]=lefthalf[i];
                    i++;
                    k++;
                    assign++;
                }
                while(j<righthalf.size()){
                    arr[k]=righthalf[j];
                    j++;
                    k++;
                    assign++;
                }
            }
            return arr;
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
    Sort * merge = new Sort();
    bubble->aprint();
    bubble->bubblesort();
    bubble->aprint();   
    insertion->insertionsort();
    insertion->aprint();
    merge->mergesort();
    merge->aprint();
}