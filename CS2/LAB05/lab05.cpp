/*
	Author: Oche Tony Ali
	Date: March 23rd 2026
	Purpose: The beginning of a card game
	Revision: None
	Citations: starter code + HW12
*/

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

// ranks are ace through 10, J, Q, K
// suits are C, D, H, S
class Card {
	private:
		string rank;
		char suit;
	
	public:
		Card() {
			// default so we can have an array of Cards
		}
		
		// no error checking .... yet
		Card(string face_val, char suit) {
			rank = face_val;
			this->suit = suit;
		}
		
		void setSuit(char s) {
			suit = s;
		}
		
		void setRank(string r) {
			rank = r;
		}
		
		string getRank() {
			return rank;
		}
		
		char getSuit() {
			return suit;
		}
		
		int getFaceVal() {
			if (rank == "J") 
				return 11;
			else if (rank == "Q") 
				return 12;
			else if (rank == "K")
				return 13;
			else
				return stoi(rank);
		}
		
		
		void displayCard() {
			if (rank == "1") {
				cout << "A of ";
			} else {
				cout << rank << " of ";
			}
			cout << suit << endl;
		}

};

// 52 cards, each unique

class Deck {
	private:
		Card deck[52];
		int num_remaining = 52;
		
		// data for initialization in the constructor
		char suits[4] = {'C', 'D', 'H', 'S'};
		string ranks[13] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
	
	public:
		Deck() {
		// seed random number generator
		srand(time(0));
		
			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 13; j++) {
					deck[i * 13 + j].setSuit(suits[i]);
					deck[i * 13 + j].setRank(ranks[j]);
				}
			}	
		}
		
		// print whole deck ... mostly for testing and debugging
		// should make a "pretty print" with the Card class' getters
		void printDeck() {
			for (int i = 0; i < num_remaining; i++) {  // since you might print after dealing some cards!
				if (i % 13 == 0)
					cout << endl;
				deck[i].displayCard();
			}
		}
		
		// shuffle deck
		void shuffleDeck() {
		
			int pos[num_remaining];        // for the position to swap with the current card
			Card temp = deck[0];
		
			for (int i = 0; i < num_remaining; i++) {  // generate the random positions
				pos[i] = rand() % num_remaining;
			}
		
			for (int i = 0; i < num_remaining; i++) {  // swap the card at i with the card at the random position
				temp = deck[i];
				int swap = pos[i];
				deck[i] = deck[swap];
				deck[swap] = temp;
			}
		
		}
		
		Card deal() {
			Card dealt_card = deck[num_remaining - 1];
			num_remaining--;
			return dealt_card;
		}
};



class Hand {
	private:
		Card cards[7];
		int num_cards = 0;
	
	public:
		Hand(Deck * the_deck) {
			for (int i = 0; i < 7; i++) {
				cards[i] = the_deck->deal();
				num_cards++;
			}
	
		}
		
		void printHand() {
			for (int i = 0; i < num_cards; i++) {  // since you might print after dealing some cards!
				if (i % 4 == 0)
					cout << endl;
				cards[i].displayCard();
			}
		
		}
		
		int searchRank(string request) { //linear search that returns index if success, -1 if fail
			for (int i = 0; i<num_cards; i++){
				if (request == cards[i].getRank()){
					return i;
				}	
			}
			return -1;
		}  
		
		int searchSuit(char request) { //linear search that returns index if success, -1 if fail
			for (int i = 0; i<num_cards; i++){
				if (request == cards[i].getSuit()){
					return i;
				}
				}
			return -1;
			}
		
		void sortRank() { //insertion search that changes array into vector, does it using vector, then turns it back
			vector <Card> arr(cards, cards + num_cards);
            Card current;
            int pos;
            for (int i = 1; i < arr.size(); i++) { //this for loop moves down the vector starting from 2nd term
				current = arr[i]; //temp saves compared value
                pos = i; //pos gets modified when assigning so we need to copy it
                while (pos > 0 && arr[pos - 1].getFaceVal() > current.getFaceVal()) { //this where comparisons happen in the while is where swaps happen
					arr[pos] = arr[pos-1]; //previous gets copied to top of list
                    pos--; //so the loop can be run again down the array
                }
                arr[pos] = current;
            }
            copy(arr.begin(), arr.end(), cards);
		}
		
		void sortSuit() { //insertion search that changes array into vector, does it using vector, then turns it back
		  vector <Card> arr(cards, cards + num_cards);
            Card current;
            int pos;

            for (int i = 1; i < arr.size(); i++) { //this for loop moves down the vector starting from 2nd term
                current = arr[i]; //temp saves compared value
                pos = i; //pos gets modified when assigning so we need to copy it
                while (pos > 0 && arr[pos - 1].getSuit() > current.getSuit()) { //this where comparisons happen in the while is where swaps happen
                    arr[pos] = arr[pos-1]; //previous gets copied to top of list
                    pos--; //so the loop can be run again down the array
                }
                arr[pos] = current;
            }
            copy(arr.begin(), arr.end(), cards);
		}
};


int main() {

	Deck *my_deck = new Deck;
	my_deck->shuffleDeck();
	Hand *my_hand = new Hand(my_deck);
	my_hand->printHand();
	my_hand->sortRank();
	my_hand->printHand();
	
	cout << "Enter a card rank you want to search for in your hand" <<endl;
	string inquiry = "0";
	cin >> inquiry;
	while(!(atoi(inquiry.c_str())>0 && atoi(inquiry.c_str())<11) && inquiry!="J" && inquiry!="Q" && inquiry!="K"){
		cout << "Please write your rank a number 1-10 or as J, Q or K" <<endl;
		cout << atoi(inquiry.c_str()) <<endl;
		cin.ignore();
		cin.clear();
		cin >> inquiry;
		}
	int result = my_hand->searchRank(inquiry);
	cout << result << endl;


	if (!(result==-1)){
		cout << "This card is " << result+1 << "th in your hand" << endl;
	} else{
		cout << "It's not in there. Sorry!" <<endl;
	}
	return 0;
}