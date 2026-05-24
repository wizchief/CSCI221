#include <iostream>

using namespace std;

// Attempts to swap the values in a and b with each other
// Works in the function but does not change the values in main
// So, this does NOT do what we'd like it to .....
void swap (int *a, int *b) {
	int temp = *a;
	*a = *b;
	*b = temp;

}

int main() {

	int x = 10;
	int y = 20;
	
	printf("Before swap x = %d and y = %d\n", x, y);
	swap(x, y);
	printf("After swap x = %d and y = %d\n", x, y);

	return 0;
}