/*

Author: Oche Tony Ali and Nolan Nelson
	Specifically, Tony worked on the overall structure whereas Nolan did everything relating to betting
Date: May 2026
Purpose: functions that, in response to a player input, does a certain poker action
Citation:

*/
#include <iostream>
#include <vector>
#include <sstream>
#include "rounds.hpp"
#include "player.hpp"

using namespace std;

void printMenu(bool cheat) {
    cout << endl;
    cout << "--------------------------------" << endl;
	cout << "Enter a number to indicate what you want to do: " << endl;
	cout << "0 to check" << endl;
	cout << "1 to raise" << endl;
	cout << "2 to fold" << endl;

    if(cheat){ //cheat will be a bool varaible in main menu
        cout << endl;
		cout << "The options below are cheating actions" << endl;
		cout << "3 to look at the next community card" << endl;
		cout << "4 to look at the whole community card set" << endl;
		cout << "5 to look at opponent hand" << endl;
		cout << "6 to look at all enemy hands" << endl;
		cout << "7 to look at full deck" << endl;
	}
    cout << "--------------------------------" << endl;
}
int rounds(int round, Player &player, vector<Player> &bots, bool cheat){ //instead of only knowing the number of players, it gets the bots vector to change bot money
    int option = 0;
    int bet;
	int pot = 0;
    do {
	    printMenu(cheat);
		// this is an efficient way to ensure that the user enters a valid number
		while (!(cin >> option)) { // checks if option had something properly entered
			cin.clear();           // clears the error
			cin.ignore();          // ignores what was entered
			cout << "Sorry, that was not a valid option.  Try again\n";
			printMenu(cheat);
		}

		switch (option) {
			case 0: //stand
    			cout << "Standing" << endl;
    			return pot; //round ends with current pot
    			break;
			case 1: //raise
				cout << "Enter how much you want to bet\n";
				cin >> bet;

				if(bet > player.getMoney()){
				    cout << "You do not have enough money to bet that much." << endl;
				}
				else if(bet < 0){
				    cout << "Bet cannot be negative." << endl;
				}
				else{
		    		player.setMoney(player.getMoney() - bet); //subtracts bet from player money
 		    		pot = pot + bet;                          //adds bet to the pot

 		    		cout << "You bet " << bet << endl;

					for(int i = 0; i < bots.size(); i++){
						if(bots[i].getMoney() >= bet){
							bots[i].setMoney(bots[i].getMoney() - bet); //subtracts bet from bot money
							pot = pot + bet;                            //adds bot bet to the pot
							cout << bots[i].getName() << " calls " << bet << endl;
							cout << bots[i].getName() << " money: " << bots[i].getMoney() << endl;
						}
						else{
							cout << bots[i].getName() << " does not have enough money to call" << endl;
						}
					}
					
					cout << endl;
 		    		cout << "Current pot: " << pot << endl;
		    		cout << "Your money: " << player.getMoney() << endl;

		    		option = 0;
				}
				break;
			case 2:
    				cout << "Folding\n";
    				return -1; //-1 means player folded
    				break;
            case 3: //look at next commmunity hand
				{if(cheat){

				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 4: //look at all community hands
				{if(cheat){

				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 5: //look at opponents hand
				{if(cheat){
					
				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 6: //look at all opponent hands
				{if(cheat){
					for(int i=0; i<bots.size(); i++){
						bots[i].printHand();
					}
				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 7: //look at deck
				{if(cheat){

				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			default:
                cout << "That was not a valid option\n";
				break;
		}  // end switch
	cin.ignore();
	} while (option !=0);   // leaving the conditional evaluation for clarity

	//put in another loop that includes all bot behaviors from here on
	return pot;
}

void printMenu_alt(bool cheat, bool all_out) {
    cout << endl;
    cout << "--------------------------------" << endl;
	cout << "Enter a number to indicate what you want to do: " << endl;
	if(all_out){cout<<"Note: you do not have sufficient funds to match the bet nor raise. Please either call or fold\n";}
	cout << "0 to call" << endl;
	if(!all_out){cout << "1 to raise\n";}
	cout << "2 to fold" << endl;

    if(cheat){ //cheat will be a bool varaible in main menu
        cout << endl;
		cout << "The options below are cheating actions" << endl;
		cout << "3 to look at the next community card" << endl;
		cout << "4 to look at the whole community card set" << endl;
		cout << "5 to look at opponent hand" << endl;
		cout << "6 to look at all enemy hands" << endl;
		cout << "7 to check if specific card exists in deck" <<endl;
		cout << "8 to look at full deck" << endl;
	}
    cout << "--------------------------------" << endl;
}

int rounds_alt(int round, Player &player, vector<int> active_players, int &pot,int &bet, bool cheat, River river, vector<Player>players, Deck* current_deck){ //instead of only knowing the number of players, it gets the bots vector to change bot money
    int RCard_n=0;
	switch(round){
		case 1:
			RCard_n=0;
			break;
		case 2:
			RCard_n=3;
			break;
		case 3:
			RCard_n=4;
			break;
		case 4:
			RCard_n=5;
			break;
	}
	int amount_taken = (bet-player.getContrib());
	int all_out = false;
	int decision=0;
	if(amount_taken>=player.getMoney()){
			all_out = true;
			amount_taken = player.getMoney();
	}
	if(!player.isPlayer()){
		decision = (player.decisionMaking(RCard_n, active_players.size(), pot, amount_taken));
		if((player.getContrib()!=0) && (decision>0)){
			decision = 0;
		}
		switch(decision){
			case -1:
				cout<< player.getName() << " is folding.\n";
				return -1;
				break;
			case 0:
				if(all_out){ 
					cout << player.getName() << " is going for an all out bet!\n";
					player.setMoney(0);
					player.setContrib(player.getContrib()+amount_taken);
					pot +=amount_taken;
					return amount_taken;
				}
				cout<< player.getName() << " is calling.\n";
				player.setMoney(player.getMoney() - amount_taken); //subtracts bet from player money
				player.setContrib(player.getContrib()+amount_taken);
				pot += amount_taken;
				return amount_taken;
				break;
			default:
				if(all_out){ 
					cout << player.getName() << " is going for an all out bet!\n";
					cout << player.getName() << " is raising by " << player.getMoney()-amount_taken <<endl;
					player.setMoney(0);
					player.setContrib(player.getContrib()+amount_taken);
					pot += amount_taken;
					return amount_taken;
				}
				if(decision+amount_taken>player.getMoney()){
					decision=player.getMoney()-amount_taken;
					cout << player.getName() << " is going for an all out bet!\n";
				}
				cout << player.getName() << " is raising by " << decision <<endl;
				bet = decision+bet;
				amount_taken+=decision;
				player.setMoney(player.getMoney() - amount_taken); //subtracts bet from player money
				player.setContrib(player.getContrib()+amount_taken);
				pot += amount_taken;
				return amount_taken;
				break;
		}
	}
	int option = 0;
    do {
	    printMenu_alt(cheat,all_out);
		cout << "Bet is currently as " <<bet<< ". Please either match that amount, raise or bow out\n";
		// this is an efficient way to ensure that the user enters a valid number
		while (!(cin >> option)) { // checks if option had something properly entered
			cin.clear();           // clears the error
			cin.ignore(100000000000, '\n');          // ignores what was entered
			cout << "Sorry, that was not a valid option.  Try again\n";
			printMenu(cheat);
		}

		switch (option) {
			case 0: //stand
    			cout << "Calling" << endl;
				if(all_out){
				    cout << player.getName() << " is going for an all out bet!\n";
					player.setContrib(player.getMoney());
					pot = pot + player.getMoney();
					player.setMoney(0);
					return amount_taken;
				}
				player.setMoney(player.getMoney() - amount_taken); //subtracts bet from player money
				player.setContrib(player.getContrib()+amount_taken);
				cout << "You have " << player.getMoney() << " left.\n";
				pot += amount_taken;
    			return amount_taken; //round ends with current pot
    			break;
			case 1: //raise
				if(all_out){
					cout << "This is not a valid option as you lack sufficient funds. Please fold or check to all in bet\n";
					break;
				}
				cout << "Enter how much do you want to raise by.\n You can raise by " << (player.getMoney()-bet) << endl;
				cin >> decision;

				if((decision+amount_taken) > player.getMoney()){
				    cout << "You do not have enough money to raise that much." << endl;
				}
				else if(decision < 0){
				    cout << "You cannot raise by a negative number." << endl;
				}
				else{
					amount_taken+=decision;
					bet+=amount_taken;
					pot +=amount_taken;    //adds bet to the pot
		    		player.setMoney(player.getMoney() - amount_taken); //subtracts bet from player money
 		    		cout << "You raise by " << decision << " making the total current bet " << bet <<endl;
					cout << "You have " << player.getMoney() << " left.\n";
					return amount_taken;
				}
				break;
			case 2:
    				cout << "Folding\n";
    				return -1; //-1 means player folded
    				break;
            case 3: //look at next commmunity hand
				{if(cheat){
					switch(RCard_n){
						default:
							river.getCard(RCard_n+1).displayCard();
							break;
						case 0:
							river.printRiver(3);
							break;
						case 5:
							cout << "You can see the whole river\n";
							break;
					}
					
				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 4: //look at all community hands
				{if(cheat){
					river.printRiver(5);
				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 5: //look at opponents hand
				{if(cheat){
					cin.ignore(100000000000, '\n');
					bool found=false;
					cout << "Enter the EXACT opponent's name or they will not be found\n";
					string input;
					while(!getline(cin,input)){
						cout << "I don't know how but you did not enter a string. Please enter a string next time\n";
						cin.clear();
						cin.ignore(100000000000, '\n');
						cout << "Enter the EXACT opponent's name or they will not be found\n";
					}

					for(int i = 0; i<players.size(); i++){
						if(input==players[i].getName()){
							players[i].printHand();
							found = true;
						}
					}
					if(!found){
						cout << "Player name not found, exiting this option\n";
					}
				}
				else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 6: //look at all opponent hands
				{if(cheat){
					for(int i = 0; i<players.size(); i++){
						cout << players[i].getName() << "'s hand\n";
						players[i].printHand();
						cout << endl;
					}
				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 7: //look at specific card in deck
				{if(cheat){ 
					cin.ignore(100000000000, '\n');
					bool found=false;
					cout << "Enter the EXACTLY as something like, Clubs 5, or, Spades Ace, or they will not be found\n";
					string input;
					while(!getline(cin,input)){
						cout << "I don't know how but you did not enter a string. Please enter a string next time\n";
						cin.clear();
						cin.ignore(100000000000, '\n');
						cout << "Enter the EXACTLY as something like, Clubs 5, or, Spades Ace, or they will not be found\n";
					}
					vector<string> utility_string;      
	    			stringstream ss(input);
					string piece;
					while (getline(ss, piece, ' ')) {		//  break the line into substrings & save in vector
	    				utility_string.push_back(piece);
					}

					int rank=0;
					char card='B';
					if(utility_string.size()==2){
						if(utility_string[0]=="Clubs"){ //start of if statement to do conversions
							card='C';
						}
						if(utility_string[0]=="Diamonds"){
							card='D';
						}
						if(utility_string[0]=="Hearts"){
							card='H';
						}
						if(utility_string[0]=="Spades"){
							card='S';
						}
						if(utility_string[1]=="Jack"){
							rank=11;
						} else if(utility_string[1]=="Queen"){
							rank=12;
						} else if(utility_string[1]=="King"){
							rank=13;
						} else if(utility_string[1]=="Ace"){
							rank=14;
						} else{
							rank=stoi(utility_string[1]);
						}								//end of lengthy if
						if(current_deck->getCard(current_deck->hash(card,rank)).getRank()!=0){
							found=true;
						}
					}else{
						found=false;
					}
				
					if(found){
						cout << input << " is in the deck\n";
					}else{
						cout << "Card not found, exiting this option\n";
					}
				}
				else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			case 8: //look at deck
				{if(cheat){
					current_deck->printDeck();
				}else{
					cout << "This is not a valid option in this mode" <<endl;
				}
				}
				break;
			default:
                cout << "That was not a valid option\n";
				break;
		}  // end switch
		
	} while (option !=0);   // leaving the conditional evaluation for clarity
	return 0;
}

bool allBetMatched(std::vector<int> active_players, vector<Player> players, int &bet){
	int amount_matched = 0;
	for(int i = 0; i<active_players.size(); i++){
		if((players[active_players[i]].getContrib()==bet) || (players[active_players[i]].getMoney()==0)){
			amount_matched++;
		}
	}
	if(amount_matched==active_players.size()){
		return true;
	}
	return false;
}