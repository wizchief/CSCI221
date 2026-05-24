/*

	Testing program for the main graph functionality


*/

#include <iostream>
#include "gboard.hpp"

using namespace std;

int main() {

	GBoard campus;
	
	campus.addVertex("Art Barn");
	campus.addVertex("Tostrud");
	campus.addVertex("Ice Arena");
	campus.addVertex("Skoglund");
	campus.addVertex("Alumni Hall");
	campus.addVertex("Christensen Hall of Music");
	campus.addVertex("Skitter Hall");
	campus.addVertex("Speech-Theater Building");
	campus.addVertex("Center for Art and Dance");
	campus.addVertex("Boe Chapel");
	campus.addVertex("Buntrock Commons");
	campus.addVertex("Rolvaag Memorial Library");
	campus.addVertex("Tomson Hall");
	campus.addVertex("Holland Hall");
	campus.addVertex("Steensland Hall");
	campus.addVertex("Old Main");
	campus.addVertex("Regents Hall");
	campus.addVertex("Hoyme Hall");
	cout << endl;
	campus.printVertices();
	
	cout << "\nCurrent pathways between buildings:" << endl;
	campus.printEdgeTable();
	
	

	return 0; 
}