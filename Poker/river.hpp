#ifndef _RIVER_HAND_H_
#define _RIVER_HAND_H_

#include "card.hpp"

class River {
    private:
        Card cards[5];          //stores the 5 community cards

    public:
        River();                //sets up a River object

        void setCard(int spot, Card c);     //puts a card into one river spot
        Card getCard(int spot);             //gets one card from the river
        void printRiver(int amount);        //prints only the amount of river cards currently dealt
};

#endif