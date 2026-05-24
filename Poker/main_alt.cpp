/*
    Authors: Nolan Nelson and Oche Tony Ali
    Date: 5/10/26
    Purpose: To combine all the poker files into a main the lets the game continue until the game has ended
    Citation: Professor Johnson as a good amount of code's structure has been reused from all our homeworks (at least the portion Tony wrote)
*/


#include "player.hpp" //includes the class that controls player and bots behaviors
#include "rounds.hpp" //includes the functions neccesary for rounds
#include "comparison.hpp" //includes the functions neccessary for winning at the end of a round
#include <fstream>
#include <vector>
#include <sstream>
#include <iostream>
#include <ctime>

using namespace std;

int main(int argc, char* argv[]){
    string player_name = "Player";
    int starting_amount = 1000;
    int bots_amount = 5;	
    bool cheat = false;
    int seed = time(0);
    bool config_works = true; //if it remains true through all the input checks then we will read off config otherwise it will use the default values below

    ifstream infile; 
	if (argc < 2) { //error checks for missing name
		cerr << "Missing file name.  Usage: ./main <inputfile>.csv . config.csv is the default name" << endl;
        config_works = false;
	} else if (argc > 2) {
        cerr << "Too long. Don't include more arguments that just ./main <inputfile>.csv" << endl;
        config_works = false;
    } else{
        infile.open(argv[1]);
        if (!infile.is_open()) { //error check if it actually opened
            cerr << "Could not open " << argv[1] << endl;
            config_works = false;
        } else{
            string config_name=argv[1];
            if ((config_name[config_name.length()-1]=='v') && (config_name[config_name.length()-2]=='s') && (config_name[config_name.length()-3]=='c') && (config_name[config_name.length()-4]=='.')){ //checks if .csv file
                config_works=true;
            }
            else{ //I didnt want to figure out how to make a reversed version in the conditonal above
                config_works=false;
            }
        }
    }
	

    if(config_works){
        string line;
        for(int i = 0; i<5; i++){ //there should only be 4 lines because there are only 4 settings
            getline(infile, line);
	    	vector<string> config_string;      // will hold both pieces of category and input
	    	stringstream ss(line);          // create the string stream from the input string
	    	string piece;	 			// each piece of config input as a string
		
	    	while (getline(ss, piece, ',')) {		//  break the line into substrings & save in vector
	    		config_string.push_back(piece);
	    	}
		
	    	if (!(config_string.size() == 2)) { //if the input is not 2 then we use default
			    cerr << "No valid input for this line. Using default" << endl;
			    continue;
		    }
            switch(i){
                case 0:
                    player_name=config_string[1];
                    break;
                case 1:
                    try{
                        if(stoi(config_string[1])>0){
                            starting_amount=stoi(config_string[1]);
                        } else{
                            cerr << "Not a number above zero. Using default 1000 \n";
                        }
                    } catch(const invalid_argument){
                        cerr << "Not a number. Using default 1000 \n";
                    } catch(const out_of_range){
                        cerr << "Number too big. Using default 1000 \n";
                    }
                    break;
                case 2:
                    try{
                        if((stoi(config_string[1])<11) && (stoi(config_string[1])>1)){
                            bots_amount=stoi(config_string[1]);
                        } else{
                            cerr << "Too many or too few bots. Choose in between 2-11. Using default of 5 \n";
                        }
                    } catch(const invalid_argument){
                        cerr << "Not a number. Using default 5 \n";
                    } catch(const out_of_range){
                        cerr << "Number too big. Using default 5 \n";
                    }
                    break;
                case 3:
                    if(config_string.size()>=2){
                        cheat = true;
                    }
                    else{
                        cheat = false;
                    }
                    break;
                case 4:
                    try{
                        seed=stoi(config_string[1]);
                    } catch(const invalid_argument){
                        cerr << "Not a number. Random seed\n";
                    } catch(const out_of_range){
                        cerr << "Number too big. Random seed\n";
                    }
                    break;
            } //switch
        } //for
        infile.close();
    } //if config

        //preable to the real thing
    srand(seed); //moved from deck since I want to create a new deck for each round but also want to have the seed config
    River river;
    Deck* current_deck = new Deck(); //make sure to delete at the start of new round (will be managed in a do while loop)
    current_deck->shuffleDeck(); //shuffles the deck before dealing cards 
    Player player(current_deck,player_name,starting_amount);
    vector<Player> players;
    players.push_back(player);
    for(int i=1; i<(bots_amount+1); i++){
        players.push_back(Player(current_deck,starting_amount,i));
    }
    int games = 0;
    int do_while_control = 1;
    vector<int> active_players;

    cout << "\nWelcome to the Texas Holdem Program created by Nolan and Tony. I hope you the user, " <<player_name<<", enjoy and not experience too many bugs\n\n";

    do {
        for(int i = 0; i < 5; i++){
            river.setCard(i,current_deck->deal());
        }
        active_players.clear();
        int j = games%(players.size());
        for(int i = 0; i<players.size(); i++){
            active_players.push_back(j);
            cout << players[j].getName() << " has " << players[j].getMoney();
            if(i==(players.size()-2)){
                cout << " and is the small blind";
            }
            if(i==(players.size()-1)){
                cout << " and is the big blind";
            }
            cout << endl;
            j++;
            if(j>=(players.size())){
                j=0;
            }
        }
        games++;
        int pot = 0;
        int bet = 0;
            //betting set up
        if((players[active_players[active_players.size()-1]].getMoney())<(starting_amount/50)){ //big blind
            players[active_players[active_players.size()-1]].setContrib(players[active_players[active_players.size()-1]].getMoney());
            pot += players[active_players[active_players.size()-1]].getContrib();
            bet=pot;
        } else{
            players[active_players[active_players.size()-1]].setContrib(starting_amount/50); 
            players[active_players[active_players.size()-1]].setMoney((players[active_players[active_players.size()-1]].getMoney())-(starting_amount/50));
            pot += players[active_players[active_players.size()-1]].getContrib();
            bet=pot;
        }
        if((players[active_players[active_players[active_players.size()-2]]].getMoney())<(starting_amount/100)){ //small blind
            players[active_players[active_players.size()-2]].setContrib(players[active_players[active_players.size()-2]].getMoney());
            pot += players[active_players[active_players.size()-2]].getContrib();
        } else{
            players[active_players[active_players.size()-2]].setContrib(starting_amount/100); 
            players[active_players[active_players.size()-2]].setMoney((players[active_players[active_players.size()-2]].getMoney())-(starting_amount/100));
            pot += players[active_players[active_players.size()-2]].getContrib();
        }
        int RCard_n = 0;
        //the main round loop
        for(int round=1; round<5; round++){
            cout << endl;
            switch(round){
                case 1:
                    cout << "Preflop betting:\n";
                    cout << "\nHand\n--------------------------------------------\n\n";
                    players[0].printHand();
                    cout << "\n--------------------------------------------\n";
                    break;
                case 2:
                    cout << "Flop betting\n";
                    cout << "\nHand\n--------------------------------------------\n\n";
                    players[0].printHand();
                    cout << "\n--------------------------------------------\n";
                    cout << "\nRiver\n--------------------------------------------\n";
                    river.printRiver(3);
                    cout << "\n--------------------------------------------\n";
                    RCard_n=3;
                    break;
                case 3:
                    cout << "Turn betting\n";
                    cout << "\nHand\n--------------------------------------------\n\n";
                    players[0].printHand();
                    cout << "\n--------------------------------------------\n";
                    cout << "\nRiver\n--------------------------------------------\n";
                    river.printRiver(4);
                    cout << "\n--------------------------------------------\n";
                    RCard_n=4;
                    break;
                case 4:
                    cout << "River betting. This is your final betting round!\n";
                    cout << "\nHand\n--------------------------------------------\n\n";
                    players[0].printHand();
                    cout << "\n--------------------------------------------\n";
                    cout << "\nRiver\n--------------------------------------------\n";
                    river.printRiver(5);
                    cout << "\n--------------------------------------------\n";
                    RCard_n=5;
                    break;
            }
            int i = 0;
            int result = 0;
            int opportunity_to_bet = 0;
            bool matched_bet = false;
            int initial_players = active_players.size();
            while(!(matched_bet) || !(opportunity_to_bet>=initial_players)){//if all out or at contrib money as well as giving going through everyone to make sure they are at money, finish the loop
                if(players[active_players[i]].getMoney()==0){ //if someone has money just let the betting round pass
                    cout << players[active_players[i]].getName() << " is currently all out and cannot bet. Pot uneffected.\n";
                    i++;
                    matched_bet = allBetMatched(active_players, players, bet);
                    opportunity_to_bet++;
                    if(i==active_players.size()){ //loops it
                        i=0;
                    }
                    continue;
                }
                players[active_players[i]].createWinning(river, RCard_n);
                result = rounds_alt(round,players[active_players[i]], active_players, pot, bet, cheat,river,players,current_deck);
                if(result==-1){ //this means fold
                    cout << players[active_players[i]].getName() << " did not add to the pot.\n";
                    active_players.erase(active_players.begin()+i);
                    i--;
                    if(active_players.size()==1){
                        players[active_players[0]].setMoney(players[active_players[0]].getMoney()+pot);
                        cout << "Congrats " <<players[active_players[0]].getName() << "! You have won by everyone else folding!\n";
                        cout << players[active_players[0]].getName() << "'s final hand was ...\n";
                        players[active_players[0]].printHand();
                        cout << endl;
                        cout << "and the river would've been...\n";
                        river.printRiver(5);
                        round=5;
                        matched_bet=true;
                        opportunity_to_bet = 1000;
                        continue;
                    }
                }else{ //means something has been added to the pot 
                    cout << players[active_players[i]].getName() << " added " << result <<" to the pot.\n";
                }
                i++;
                if(i>=active_players.size()){ //loops it if exceeds or equal to size. Can exceed in special erase cases.
                    i=0;
                }
                cout << endl;
                cout << "Current pot: " << pot << endl;
                opportunity_to_bet++;
                matched_bet = allBetMatched(active_players, players, bet);
            } //betting loop
            for(int i=0; i<players.size();i++){
                players[i].setContrib(0);
            }
            opportunity_to_bet=0;
            bet=0;
        } //round loop
        if(active_players.size()!=1){//if win by default shouldnt do any of this
            //create final 7-card hands
            vector<Player*> final_players;
            for(int i = 0; i < active_players.size(); i++){
                players[active_players[i]].createWinning(river, 5);
                cout << players[active_players[i]].getName() << "'s hand\n";
                players[active_players[i]].printHand();
                cout << endl;
                final_players.push_back(&players[active_players[i]]);
            }
            cout << "\nRiver\n";
            river.printRiver(5);

        
            int winningScore = Winner_alt(final_players);
            int share = pot/final_players.size();
            int remainder = pot%final_players.size();
            for(int i = 0; i<final_players.size(); i++){
                final_players[i]->setMoney(final_players[i]->getMoney()+share);
            }
            final_players.back()->setMoney(final_players.back()->getMoney()+remainder);
            final_players.clear();
            cout << "Winning score: " << winningScore << " which wins them " << pot <<endl;
        }
        for(int i = 0; i<players.size(); i++){
            if(players[i].getMoney()==0){
                if(players[i].isPlayer()){
                    cout << "You ran out of money\n";
                    return 0;
                }
                cout << players[i].getName() << " has run out of money\n";
                players.erase(players.begin()+i);
                i=0; //starts from the top of players against for safety reasons
            }
        }
            
        if(players.size()==1){
            cout << "You have won. Congrats\n.";
            return 0;
        }
        
        cout << "Press any number to continue, press 2 to stop\n";
        while (!(cin >> do_while_control)) { // checks if option had something properly entered
            cout << "Press any number to continue, press 2 to stop\n";
            cin.clear();           // clears the error
			cin.ignore(100000000000, '\n');;          // ignores what was entered
			cout << "Sorry, that was not a valid option.  Try again\n";
		}
        cin.ignore(100000000000, '\n');;
        delete current_deck;
        current_deck = new Deck();
        current_deck->shuffleDeck();
        for(int i = 0; i<players.size(); i++){
            players[i].setCard(0,current_deck->deal());
            players[i].setCard(1,current_deck->deal());
        }

    } while (do_while_control!=2);

    //last thing of main project. Cool output file to compare games
    return 0;
} //main program