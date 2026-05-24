#include "deck.hpp"
#include "river.hpp" //main.cpp needs it
#include <string>

#ifndef _PLAYER_H_
#define _PLAYER_H_

class Player{
	private:
		Card hand[2];
        Card *winning; //will point to the start of the array
        int total_money;
        int pot_contribution;
		std::string name;
        bool humanplayer;
	
	public:
        Player(Deck* current_deck, std::string input_n, int input_amount); //this is the player construction 
        Player(Deck* current_deck, int input_amount, int bot_number); //this is a player construction 
        int getMoney();
        void setMoney(int money);
        int getContrib();
        void setContrib(int amount);
        std::string getName();              //returns the player's name
        void setName(std::string playerName); //changes the player's name
        Card getCard(int spot);             //gets one card from the player's hand
        void setCard(int spot, Card c); // sets a card in a certain spot 
        Card* getHand(); //gives hand
        void printHand(); //prints hand
        void createWinning(River river, int RCard_n); //this creates what the player's winning hand will look like and sorts it according to rank
        Card* getWinning(); //this returns the hand used to determine winning
        bool isPlayer();
        bool winningHand(int RCard_n); //this is used in decision making to determine if a winning hand is found (high pair or two pair and above)
        int decisionMaking(int RCard_n, int player_amount, float pot_amount, int bet_amount); //returns -1 if the bot wants to fold, 0 if call and a positive if raise (for bots)
};
#endif