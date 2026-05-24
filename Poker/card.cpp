/*

Author: Oche Tony Ali
Date: May 2026
Purpose: The cpp part of the class that lets use cards for poker. Card hold three info, rank, suit and if marked or not
Citation: Tony's Lab05 (which is subsequently is an assignemnt Barbara Johnson wrote for)

*/

#include "card.hpp"
#include <iostream>

	Card::Card() {
		// default so we can have an array of Cards (idk why)
	}
		
	Card::Card(int face_val, char suit) { //no error checking
			rank = face_val;
			this->suit = suit;
			mark=false;
	}
		
	void Card::setSuit(char s) {
		suit = s;
	}
		
	void Card::setRank(int r) {
		rank = r;
	}

	void Card::markCard() {
		mark = true;
	}

	void Card::unmarkCard() {
		mark = false;
	}

	int Card::getFaceVal() {
    return rank;
	}
		
	int Card::getRank() {
		return rank;
	}
		
	char Card::getSuit() {
		return suit;
	}

	bool Card::getMark() {
		return mark;
	}
		
		
	void Card::displayCard() {
		switch(rank) {
            case 14:
			    std::cout << "Ace of ";
                break;
            default:
			    std::cout << rank << " of ";
                break;
            case 11:
                std::cout << "Jack of ";
                break;
            case 12:
                std::cout << "Queen of ";
                break;
            case 13:
                std::cout << "King of ";
                break;

		}
		switch(suit){
			case 'C':
				std::cout << "Clubs\n";
				break;
			case 'D':
				std::cout << "Diamonds\n";
				break;
			case 'H':
				std::cout << "Hearts\n";
				break;
			case 'S':
				std::cout << "Spades\n";
				break;
		}
	}