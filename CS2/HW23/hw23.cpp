/*
	Code written by St. Olaf College faculty
	Modified by Barbara Z Johnson to make sure it will work as expected when completed
    Modified by Oche Tony Ali for the assignment
    Date modified by Tony: 5/8/2026
    Purpose: Max Heap HW

*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// zero rooted heap
class MaxHeap {
private:
    vector<int> heap;

    int parent(int i) {
        return (i - 1) / 2; }

    int leftChild(int i) {
        return 2 * i + 1; }

    int rightChild(int i) {
        return 2 * i + 2; }

    // Heapify a subtree rooted at index i
    void heapify(int i) {
        int largest = i;
        int left = leftChild(i);
        int right = rightChild(i);

        if (left < heap.size() && heap[left] > heap[largest]) {
            largest = left;
        }

        if (right < heap.size() && heap[right] > heap[largest]) {
            largest = right;
        }

        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapify(largest);
        }
    }

public:
    // Constructor
    MaxHeap() {}

    // Insert a value into the heap
    void insert(int value) {
        heap.push_back(value);
        int i = heap.size() - 1;  // finding the index

        while (i > 0 && heap[parent(i)] < heap[i]) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    // Get the maximum element (root of the heap)
    // Throws exception if the tree is empty
    int getMax() {
        try{
            if (heap.empty()) {
                throw runtime_error("Heap is empty");
            }
        }
        catch (runtime_error &e){
            cout << e.what() <<endl;
            return 0;
        }
        return heap[0];
    }

    // Remove and return the maximum element
    // Throws exception if the tree is empty
    int extractMax() {
        try{
            if (heap.empty()) {
                throw runtime_error("Heap is empty");
            }
        }
        catch (runtime_error &e){
            cout << e.what() <<endl;
            return 0;
        }
        int max = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        heapify(0);

        return max;
    }

    // Check if the heap is empty
    bool isEmpty() {
        return heap.empty();
    }

	// Print the Heap
	// Throw an exception if the heap is empty
    void printHeap() {
        try{
            if(heap.empty()){
                throw runtime_error("Heap is empty so you cannot print");
            }
        }
        catch (runtime_error &e){
            cerr << e.what() <<endl;
            return;
        }
        queue<int> index;
        index.push(0);
        while(!index.empty()){
            cout << heap[index.front()] << " ";
            if(heap.size()>leftChild(index.front())){
                index.push(leftChild(index.front()));
            }
            if(heap.size()>rightChild(index.front())){
                index.push(rightChild(index.front()));
            }
            index.pop();
        }
        cout<<endl;
    }
};

int main() {
    MaxHeap maxHeap;
 
 	// add to the heap
    maxHeap.insert(10);
 	maxHeap.insert(12);
    maxHeap.insert(34);
 	
 	// extract and print from the heap
    maxHeap.extractMax();
    maxHeap.printHeap();
 	
 	// cause extractMax to throw its exception ... and handle it
 	maxHeap.extractMax();
    maxHeap.extractMax();
    maxHeap.extractMax();

    // cause getMax to throw its exception ... and handle it
    maxHeap.getMax();
    
 	// cause the printHeap method to throw its exception ... and handle it
 	maxHeap.printHeap();
 	

	cout << "Your assignment responses: " << endl;
    cout << "What does pop_back() function in the above code do ?" << endl;
    cout << " Answer: Removes the last element of the heap (after moving the head to the back)" << endl;
    cout << "What does push_back() function in the above code do ?" << endl;
    cout << " Answer: Add a value to the end of the heap (then organizes it if itoo big)" << endl;
    cout << "What does back() function in the above code do ?" << endl;
    cout << " Answer: Gives you a reference to the back value that you then change to the max value" << endl;
    cout << "What order of traversal did you choose for the printHeap method?" << endl;
    cout << " Answer: Level order" << endl;
    cout << "Why did you choose this traversal order for printing?" << endl;
    cout << " Answer: It follows the structure of a complete binary tree" << endl;
    cout << "What is the index for the root in this implementation?" << endl;
    cout << " Answer: 0" << endl;
    cout << "Why is the heapify() method private?" << endl;
    cout << " Answer: No one but the class should need to use the heapify with how the public methods are written" << endl;
    
    return 0;
}

