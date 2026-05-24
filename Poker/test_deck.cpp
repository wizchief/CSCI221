#include <iostream>
#include "card.hpp"
#include "deck.hpp"
#include "player.hpp"
#include "river.hpp"

using namespace std;

void printSimpleWinner(Player player, Player bot, River river);

int main() {

    River river;
    Deck deck;
    Deck* current_deck = &deck;
    Player player(current_deck,"player",1000);
    Player bot(current_deck,1000,1);

    deck.shuffleDeck();

    player.setCard(0, deck.deal());
    player.setCard(1, deck.deal());

    bot.setCard(0, deck.deal());
    bot.setCard(1, deck.deal());

    for (int i = 0; i < 5; i++) {
        river.setCard(i, deck.deal()); //deals one card into each river spot
    }

    cout << player.getName() << " hand:" << endl;   //prints the player's name before the hand
    player.printHand();                             //prints the player's 2 cards

    cout << endl;                                   //prints a blank line

    cout << bot.getName() << " hand:" << endl;      //prints the bot's name before the hand
    bot.printHand();                                //prints the bot's 2 cards

    cout << endl;
    cout << "River:" << endl;
    river.printRiver();

    printSimpleWinner(player, bot, river);

    return 0;
}