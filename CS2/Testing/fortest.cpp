#include <iostream>
#include <fstream>
using namespace std;

int main(){
ifstream in_stream;
ofstream out_stream;
int inputn;

out_stream.open("anotherFile.txt");
out_stream << 25;
out_stream << 15 << endl;
out_stream << 101 << endl;

in_stream.open("anotherFile.txt");
in_stream >> inputn;
cout << inputn;
in_stream >> inputn;
cout << inputn;
}