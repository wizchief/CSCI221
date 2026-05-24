/*

Author: Nolan Nelson and Oche Tony Ali
*/

#include "river.hpp"
#include "player.hpp"
#include "comparison.hpp"
#include "winchance.hpp"
#include <vector>
#include <iostream>
using namespace std;

Player::Player(Deck* current_deck, std::string input_n, int input_amount){ //this is the player consturction
    hand[0]=current_deck->deal();//fill hand with draws
    hand[1]=current_deck->deal();
    hand[0].markCard();
    hand[1].markCard();
    name = input_n; //set name, default name should be player if no name
    total_money = input_amount; //set amount of money, default should be 1000 
    pot_contribution=0;
    winning = NULL;
    humanplayer=true;
}
Player::Player(Deck* current_deck, int input_amount, int bot_number){ //this is the bot construction
    hand[0]=current_deck->deal();//fill hand with draws
    hand[1]=current_deck->deal();
    hand[0].markCard();
    hand[1].markCard();
    name = "Bot " + to_string(bot_number);  //converts bot_number to a string so the bot name prints correctly
    total_money = input_amount; //set amount of money
    pot_contribution=0;
    winning = NULL;
    humanplayer=false;
}

int Player::getMoney() {
    return total_money;
}

void Player::setMoney(int money) {
    total_money = money;
}

int Player::getContrib(){
    return pot_contribution;
}

void Player::setContrib(int amount){
    pot_contribution=amount;
    return;
}

void Player::setCard(int spot, Card c) {
    if (spot >= 0 && spot < 2) {
        hand[spot] = c;
        hand[spot].markCard();
    }
}

Card* Player::getHand(){
    return hand;
}

void Player::printHand() {
    for (int i = 0; i < 2; i++) {
        hand[i].displayCard();
    }
}

string Player::getName() {          //function that gives back the player's name
    return name;                    //returns the private name variable
}

void Player::setName(string playerName) {   //function that changes the player's name
    name = playerName;                      //sets name equal to whatever was passed in

}

Card Player::getCard(int spot) {
    //only return a card if the spot is 0 or 1
    if (spot >= 0 && spot < 2) {
        return hand[spot];
    }

    return hand[0]; //backup return so the function always gives back a Card
}

void Player::createWinning(River river, int RCard_n){ //creates winner then sorts it with insertion sort (thank you previous Tony for the sort)
    if(winning!=NULL){
        delete winning;
    }
    winning = new Card[RCard_n+2];
    winning[0] = hand[0]; //puts the player's 2 cards into the first 2 spots
    winning[1] = hand[1];

    for(int i = 0; i < RCard_n; i++){  //puts in the river cards into the array according to how large the array is
        winning[i+2] = river.getCard(i);
    }

    vector <Card> arr(winning, winning + (RCard_n+2));
    Card current;
    int pos;

    for (int i = 1; i < arr.size(); i++) { //this for loop moves down the vector starting from 2nd term
        current = arr[i]; //temp saves compared card
        pos = i; //pos gets modified when assigning so we need to copy it
        while (pos > 0 && arr[pos - 1].getRank() > current.getRank()) { //this where comparisons happen in the while is where swaps happen
            arr[pos] = arr[pos-1]; //previous gets copied to top of list
                pos--; //so the loop can be run again down the array
            }
            arr[pos] = current;
        }

    copy(arr.begin(), arr.end(), winning);
}

Card* Player::getWinning(){
    return winning;
}

bool Player::isPlayer(){
    return humanplayer;
}

bool Player::winningHand(int RCard_n){
    if(straight(winning,RCard_n,true) || flush(winning,RCard_n,true) || checkPair(winning,RCard_n,true) || overCardPair(winning,RCard_n,true)){
        return true;
    } else{
        return false;
    }
}

int Player::decisionMaking(int RCard_n, int player_amount, float pot_amount, int bet_amount){ //returns -1 if the bot wants to fold, 0 if call and a positive if raise.
    float equity = 0;
    float pot_odds = bet_amount/(pot_amount+bet_amount);
    if(RCard_n==0){
        equity = preflop(*this, player_amount)/100;
    } else if(RCard_n==3){
        if(winningHand(RCard_n)==true){ //the bots will always call if they have a winning hand
            return 0;
    }
        equity = outs(winning,RCard_n)/47.0 + outs(winning,RCard_n)/46.0; //I should figure out why winning needs to be an reference
    } else if(RCard_n==4){
        if(winningHand(RCard_n)==true){ //the bots will always call if they have a winning hand
            return 0;
    }
        equity = outs(winning,RCard_n)/46.0;
    } else{
        if(winningHand(RCard_n)==false && (pot_odds>=(.25))){
            return -1;
        } else if(winningHand(RCard_n)==true){
            return 0;
        } else{
            return 0;
        }
    }
    if(equity<pot_odds){
        return -1;
    } else if(pot_odds==equity){
        return 0;
    } else{
        return (((equity-pot_odds)*(pot_amount+bet_amount))/((rand()%3)+1));
    }
}

