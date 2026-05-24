#include "card.hpp"

#ifndef _DECK_H_
#define _DECK_H_
class Deck {
    private:
        Card deck[52];
        int num_remaining=52;
        int position[52]; //fixing to 52 cards
    public:       
        Deck(); //seed initializing of deck. Determines how it is shuffled   
        Card getCard(int position);
        int hash(char suit, int rank);//hashes
        void printDeck();//prints deck in reverse draw order
        void shuffleDeck();//shuffles deck
        Card deal();
        

};
#endif