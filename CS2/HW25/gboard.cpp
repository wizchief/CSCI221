/*

	Game "board" as an adjacency matrix
	
	Author: Barbara Johnson
	Date: August 2025
	
*/

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include "gboard.hpp"

using namespace std;

	// constructor
	GBoard::GBoard() {
		buildings.reserve(NUM_BLDGS); 
		
		for (int i = 0; i < NUM_BLDGS; i++) {
			for (int j = 0; j < NUM_BLDGS; j++) {
				edges[i][j] = 0;
			}
		}
	}  // constructor
		 
	int GBoard::addVertex(string bldg) {
		buildings.push_back(bldg);
		return buildings.size();
	}
		
	bool GBoard::addEdge(int x, int y) {
		edges[x][y] = 1;
		edges[y][x] = 1;
		return false;
	}
	
	bool GBoard::addEdge(int x, int y, int weight) {
		edges[x][y] = weight;
		edges[y][x] = weight;
		return false;
	}
		
	bool GBoard::find(string bldg) {
		for(int i=0; i<buildings.size(); i++){
			if(buildings[0]==bldg){
				return true;
			}
		}

		return false;
	}
	
	void GBoard::printVertices() {
		cout << "Buildings with vertex number:" << endl;
		for (int i = 0; i < buildings.size(); i++) {
			printf("%2d: ", i);
			cout << buildings[i] << endl;
		}
	}
		
	void GBoard::printEdgeTable() {
		cout << "   " ;
		cout << "=======================================" << endl;
		for (int i = 0; i < NUM_BLDGS; i++) {
			printf("%2d || ", i);
			for (int j = 0; j < NUM_BLDGS; j++) {
				cout << edges[i][j] << " ";
			}
			cout << endl;
		}
		
	
	}
		
	bool GBoard::BFS(int start) {
		queue<int> to_visit;
		int visited[NUM_BLDGS]={0};
		int current=0;

		to_visit.push(start);

		while(!(to_visit.empty())){
			current = to_visit.front();
			to_visit.pop();

			for(int i=0; i<NUM_BLDGS; i++){
				if(edges[current][i] !=0 && visited[i]==0){
					to_visit.push(i);
					visited[i]=1;
				}
			}
		}
		
		int check_v = 0;
		bool success = true;
		while(success && check_v <NUM_BLDGS){
			if(visited[check_v]==0){
				return false;
			}
			check_v++;
		}
		return true;
	}
