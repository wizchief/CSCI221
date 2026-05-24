#include "river.hpp"
#include <iostream>

using namespace std;

River::River() {
    //nothing needed here yet
    //the river cards will be added later with setCard()
}

void River::setCard(int spot, Card c) {
    //only add the card if the spot is between 0 and 4
    if (spot >= 0 && spot < 5) {
        cards[spot] = c; //puts the card into that river spot
    }
}

Card River::getCard(int spot) {
    //only return the card if the spot is between 0 and 4
    if (spot >= 0 && spot < 5) {
        return cards[spot]; //gives back the card at that spot
    }

    return cards[0]; //backup return so the function always returns a Card
}

void River::printRiver(int amount) {
    //prints all 5 community cards
    for (int i = 0; i < amount; i++) {
        cards[i].displayCard();
    }
}