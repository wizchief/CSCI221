/*
Author: Oche Tony Ali
Date: May 14 2026
Purpose: To test all the functions if given random cards
*/
#include <iostream>
#include "comparison.hpp"
#include "player.hpp"

using namespace std;

int main(){
    srand(time(0));
    Deck deck;
    deck.shuffleDeck();
    Player player(&deck,"player",1000);
    River river;
    int RCard=4;
    bool mid_round=true;
    if(false){//set to true if you want to do a random test
        for(int i = 0; i < RCard; i++){
            river.setCard(i, deck.deal());
        }
    }
    if(false){//royal flush
        player.setCard(0,Card(14,'C'));
        player.setCard(1,Card(13,'C'));
        river.setCard(0,Card(12,'C'));
        river.setCard(1,Card(11,'C'));
        river.setCard(2,Card(10,'C'));
        river.setCard(3,Card(9,'C'));
    }
    switch(2){//false is nothing, 2pair = 2, set = 3, quad = 4, check mark sys = 5, low flush = 6
        case 2:
            player.setCard(0,Card(14,'C'));
            player.setCard(1,Card(12,'C'));
            river.setCard(0,Card(14,'C'));
            river.setCard(1,Card(12,'C'));
            river.setCard(2,Card(10,'C'));
            river.setCard(3,Card(9,'C'));
            break;
        case 3:
            player.setCard(0,Card(14,'C'));
            player.setCard(1,Card(14,'C'));
            river.setCard(0,Card(14,'C'));
            river.setCard(1,Card(11,'C'));
            river.setCard(2,Card(10,'C'));
            river.setCard(3,Card(9,'C'));
            break;
        case 4:
            player.setCard(0,Card(14,'C'));
            player.setCard(1,Card(14,'C'));
            river.setCard(0,Card(14,'C'));
            river.setCard(1,Card(14,'C'));
            river.setCard(2,Card(10,'C'));
            river.setCard(3,Card(9,'C'));
            break;
        case 5:
            player.setCard(0,Card(10,'C'));
            player.setCard(1,Card(9,'C'));
            river.setCard(0,Card(14,'C'));
            river.setCard(1,Card(11,'C'));
            river.setCard(2,Card(14,'C'));
            river.setCard(3,Card(14,'C'));
            break;
        case 6:
            player.setCard(0,Card(10,'C'));
            player.setCard(1,Card(5,'C'));
            river.setCard(0,Card(4,'C'));
            river.setCard(1,Card(3,'C'));
            river.setCard(2,Card(2,'C'));
            river.setCard(3,Card(14,'C'));
            break;
    }
    cout << "Hand\n";
    player.printHand();
    player.createWinning(river,RCard);
    cout<< "River\n";
    river.printRiver(RCard);
    cout << "Straight:" << straight(player.getWinning(),RCard,mid_round) <<endl;
    cout << "Flush:" << flush(player.getWinning(),RCard,mid_round) <<endl;
    cout << "Pair/Set/Quad:" << checkPair(player.getWinning(),RCard,mid_round) <<endl;
    cout << "High Card:" << highCard(player.getWinning(),RCard,mid_round) <<endl;
    cout << "Straight Flush:" << straightFlush(player.getWinning(),RCard,mid_round) <<endl;
}