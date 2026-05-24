/*

	Game "board" as an adjacency matrix
	
	Author: Barbara Johnson
	Date: August 2025
	
*/

#ifndef _GBOARD_H
#define _GBOARD_H

#define NUM_BLDGS 18

#include <string>
#include <vector>

using namespace std;

class GBoard {

	private:
		vector<string> buildings;							// so I can use push_back()
		int edges[NUM_BLDGS][NUM_BLDGS];
	
	public:
		// constructor
		GBoard();
		
		int addVertex(string bldg);
		
		bool addEdge(int x, int y);
		bool addEdge(int x, int y, int weight);
		
		bool find(string bldg);
		
		void printVertices();
		void printEdgeTable();
		
		bool BFS(int start);

};


#endif