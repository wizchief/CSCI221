/*

Author: Oche Tony Ali
Date: May 2026
Purpose: The hpp part of the class that lets use cards for poker. Card hold three info, rank, suit and if marked or not
Citation: Tony's Lab05 (which is subsequently is an assignemnt Barbara Johnson wrote for)

*/

#ifndef _CARD_H_
#define _CARD_H_

class Card {
	private:
		int rank;
		char suit;
                bool mark;
	
	public:
                Card();
                Card(int face_val, char suit);
                void setSuit(char s);
                void setRank(int r);
                void markCard();
                void unmarkCard();
                int getRank();
                char getSuit();
                int getFaceVal();
                bool getMark();
                void displayCard();
};
#endif