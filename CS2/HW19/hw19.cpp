/* Program to demonstrate variable initialization and compiler-based size inferences 

	Original program written by the faculty of Grinnell College
	Ported to C++ by Barbara Z. Johnson
	Revised: July 2025
 
 	
 */
#include <iostream>

using namespace std;

void sizeDemo(int x, int y, int arr[2][2]) {
	cout << "Size of an " << x << " x " << y << " array of ints should be: " ;
	cout << x * y * 4 << " bytes" << endl;

	cout << "But sizeof() gives: " << sizeof(arr) << endl;

}


int main (void){
  int i; // counter variable

  int array1[][3] = {{4, 5, 3}, {5, 3, 5}, {5, 2, 8}};
  int array2[][5] = {{3, 4, 1}, {6, 3, 2, 4, 1}, {3, 5}};
  int array3[2][2] = {{5, 3}, {2, 1}};
  // int array4[3][] = {{2, 4, 3}, {4, 4, 1}, {1, 2, 3}};
  // int array5[][] = {{3, 2, 1}, {4, 3, 2}, {2, 4, 6}};
  int array6[][4] = {{0,1,2,3},{2,4,6,8},{3,6,9,12}};

  printf("array1 size = %lu\n", sizeof(array1)); 
  for (i = 0; i < 3; i++)
    printf("\tsize of row %d:  %lu\n", i, sizeof(array1[i]));
  printf("\n");
  for (int i = 0; i<3; i++){
    cout << "Row " << i+1 << endl;
    for (int j = 0; j<3; j++){
      cout << array1[i][j] << " ";
    }
    cout << endl;
  }
  
  cout << "\nTrying sizeDemo() on array3\n";
  sizeDemo(2, 2, array3);
  cout << endl;

  printf("array2 size = %lu\n", sizeof(array2)); 
  for (i = 0; i < 3; i++)
    printf("\tsize of row %d:  %lu\n", i, sizeof(array2[i]));
  printf("\n");

    for (int i = 0; i<3; i++){
    cout << "Row " << i+1 << endl;
    for (int j = 0; j<5; j++){
      cout << array2[i][j] << " ";
    }
    cout << endl;
  }

  printf("array3 size = %lu\n", sizeof(array3)); 
  for (i = 0; i < 2; i++)
    printf("\tsize of row %d:  %lu\n", i, sizeof(array3[i]));
  printf("\n");

  for (int i = 0; i<2; i++){
    cout << "Row " << i+1 << endl;
    for (int j = 0; j<2; j++){
      cout << array3[i][j] << " ";
    }
  cout << endl;

  cout << "array4" << endl;
  for (int i = 0; i<3; i++){
    cout << "Row " << i+1 << endl;
    for (int j = 0; j<4; j++){
      cout << array6[i][j] << " ";
    }
  cout << endl;
  
  }
} // main
}