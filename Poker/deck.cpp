/*

Author: Oche Tony Ali
Date: May 2026
Purpose: To create standard decks and ass

*/

#include "deck.hpp"
#include "card.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

    Deck::Deck(){

        for (int i = 0; i < 4; i++) { //creates a deck by putting in cards in order of 2-14 of suit C, D, H, S as well as a mirror array that holds positions of a card
		    for (int j = 0; j < 13; j++) {
                switch (i){
                case 0:
                    deck[i * 13 + j].setSuit('C');
                    break;
                case 1:
                    deck[i * 13 + j].setSuit('D');
                    break;
                case 2:
                    deck[i * 13 + j].setSuit('H');
                    break;
                case 3:
                    deck[i * 13 + j].setSuit('S');
                    break;
                }
				deck[i * 13 + j].setRank(j + 2); // makes ranks 2-14 so Ace is high
                deck[i * 13 + j].unmarkCard();
                position[i * 13 + j] = i * 13 + j; 
            }
        }
    }

    Card Deck::getCard(int position){
        if(position>52 || position<0){
            return Card(0,'B');
        }
        return deck[position];
    }

    int Deck::hash(char suit, int rank){ //tells you where in the array a certain card is positioned
        int value=0;
        if((rank<15) && (rank>1)){
            value = (rank-2);
        } else{
            value=130; //gives a position way out there
        }
        switch (suit){
                case 'D':
                    value += 13;
                    break;
                case 'H':
                    value += 26;
                    break;
                case 'S':
                    value += 39;
                    break;
                case 'B':
                    value += 130; //gives a position that'll be WAAAAY out
                    break;
                }
        return value;
    }
    
    void Deck::printDeck() { //prints deck in order of how it is shuffled
		for (int i = 0; i < 52; i++) {  // since you might print after dealing some cards!
			if (i % 13 == 0){
				std::cout << std::endl;
            }
            if(deck[i].getRank()!=0){
                deck[i].displayCard();
            }
		}
        return;
	}
    
	void Deck::shuffleDeck() { //shuffles the position array and uses the values in there to pull cards from the deck in deal
		int pos[num_remaining];        // for the position to swap with the current card
		int temp = position[0];
	
		for (int i = 0; i < num_remaining; i++) {  // generate the random positions
			pos[i] = rand() % num_remaining;
		}
	
		for (int i = 0; i < num_remaining; i++) {  // swap the card at i with the card at the random position
			temp = position[i];
			int swap = pos[i];
			position[i] = position[swap];
			position[swap] = temp;
		}
        return;
	}

    Card Deck::deal() { //deals cards from the back of position then sets num_remaining so you won't pull from an already pulled card
		Card dealt_card = deck[position[num_remaining - 1]];
        deck[position[num_remaining - 1]].setSuit('B');
        deck[position[num_remaining - 1]].setRank(0);
		num_remaining--;
		return dealt_card;
	}  