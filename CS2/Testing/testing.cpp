#include <iostream>
#include <math.h>
#include <cmath>

using namespace std;

int checkA(int n) {
	int count = 0;
	for (int i = 0; i < n; i++){
   		for (int j = 0; j < n; j++){
       	count = count +1;
   }
}

	return count;
} // check A

int checkB(int n) {
	
	int count = 0;
	for (int i = 0; i < n; i++){
   		count = count + 1;
}

	return count;
}  // check B

int checkC(int n) {

	int i = n;
 	int count = 0;
	while (i > 0){
    count = count + 1;
    i = i / 2; //Note: integer division
	}
	
	return count;
} // check C

int checkD(int n) {

int count = 0;
for (int i = 0; i < n; i++){
    for (int j = 0; j < n; j++){
        for (int k = 0; k < n; k++){
            count = count +1;
        }
    }
}

	return count;


} // check D

int checkE(int n) {

int count = 0;
for (int i = 0; i < n; i++){
    count = count + 1;
}
for (int j = 0; j < n; j++){
    count = count + 1;
}
for (int k = 0; k < n; k++){
    count = count + 1;
}

return count;

} // check E



int main () {

	const int n = 100;
	
	cout << "\nFor n = " << n << " these are the values for common Big - O functions: " << endl;
	cout << "Constant: " << 1 << endl;
	cout << "Log n: " << log(n) << endl;
	cout << "Linear, i.e. n : " << n << endl;
	cout << "n log n: " << n * log(n) << endl;
	cout << "Quadratic, i.e. n * n : " << n * n << endl;
	cout << "Cubic, i.e. n * n * n :" << pow(n, 3) << endl;
	cout << "Exponential: " << pow(2, n) << endl;
	
	
	cout << "===================================================================" << endl;
	cout << "The number of iterations for A: " << checkA(n) << endl;
	cout << "What did you decide was the complexity?  Where you correct? " << endl;
	cout << "===================================================================" << endl;	
	cout << "The number of iterations for B: " << checkB(n) << endl;
	cout << "What did you decide was the complexity?  Where you correct? " << endl;
	cout << "===================================================================" << endl;
	cout << "The number of iterations for C: " << checkC(n) << endl;
	cout << "What did you decide was the complexity?  Where you correct? " << endl;
	cout << "===================================================================" << endl;
	cout << "The number of iterations for D: " << checkD(n) << endl;
	cout << "What did you decide was the complexity?  Where you correct? " << endl;
	cout << "===================================================================" << endl;
	cout << "The number of iterations for E: " << checkE(n) << endl;
	cout << "What did you decide was the complexity?  Where you correct? " << endl;
	cout << "===================================================================" << endl;


	return 0;
}