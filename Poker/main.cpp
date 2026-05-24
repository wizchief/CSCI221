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
	}

    if (argc > 2) {
        cerr << "Too long. Don't include more arguments that just ./main <inputfile>.csv" << endl;
        config_works = false;
    }
	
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
                    if(config_string[1] == "true"){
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
    } //if config

    srand(seed); //moved from deck since I want to create a new deck for each round but also want to have the seed config
    River river;
    Deck* current_deck = new Deck(); //make sure to delete at the start of new round (will be managed in a do while loop)
    current_deck->shuffleDeck(); //shuffles the deck before dealing cards 
    Player player(current_deck,player_name,starting_amount);
    vector<Player> bots_vector;
    for(int i=1; i<(bots_amount+1); i++){
        bots_vector.push_back(Player(current_deck,starting_amount,i));
    }

    int pot = 0;
    int roundPot = 0;

    //preflop betting
    cout << endl;
    cout << "Preflop betting:" << endl;
    cout << "Hand" <<endl;
    player.printHand();
    roundPot = rounds(1, player, bots_vector, cheat);

    if(roundPot == -1){
        cout << "Player folded. Round is over." << endl;
        return 0;
    }

    pot = pot + roundPot;
    cout << endl;
    cout << "Total pot so far: " << pot << endl;
    cout << "--------------------------------" << endl;

    //deal flop
    for(int i = 0; i < 3; i++){
        river.setCard(i, current_deck->deal());
    }

    cout << endl;
    cout << "Hand" <<endl;
    player.printHand();
    cout << "Flop:" << endl;
    river.printRiver(3);

    //flop betting
    cout << endl;
    cout << "Flop betting:" << endl;
    roundPot = rounds(2, player, bots_vector, cheat);

    if(roundPot == -1){
        cout << "Player folded. Round is over." << endl;
        return 0;
    }

    pot = pot + roundPot;

    //deal turn
    river.setCard(3, current_deck->deal());

    cout << endl;
    cout << "Hand" <<endl;
    player.printHand();
    cout << "Turn:" << endl;
    river.printRiver(4);

    //turn betting
    cout << endl;
    cout << "Turn betting:" << endl;
    roundPot = rounds(3, player, bots_vector, cheat);

    if(roundPot == -1){
        cout << "Player folded. Round is over." << endl;
        return 0;
    }

    pot = pot + roundPot;

    //deal river
    river.setCard(4, current_deck->deal());

    cout << endl;
    cout << "Hand" <<endl;
    player.printHand();
    cout << "River:" << endl;
    river.printRiver(5);

    //river betting
    cout << endl;
    cout << "River betting:" << endl;
    roundPot = rounds(4, player, bots_vector, cheat);

    if(roundPot == -1){
        cout << "Player folded. Round is over." << endl;
        return 0;
    }

    pot = pot + roundPot;

    cout << endl;
    cout << "Final pot: " << pot << endl;

    //create final 7-card hands
    player.createWinning(river, 5);

    for(int i = 0; i < bots_vector.size(); i++){
        bots_vector[i].createWinning(river, 5);
    }

    //put everyone into one vector so Winner can compare them
    vector<Player> final_players;
    final_players.push_back(player);

    for(int i = 0; i < bots_vector.size(); i++){
        final_players.push_back(bots_vector[i]);
    }

    int winningScore = Winner(final_players);
    cout << "Winning score: " << winningScore << endl;

    //from here out you'll do a do while loop depending if they want to quit the game or lost money or everyone else has lost
    //in the do while loop you'll need to figure out which players lost AND stop doing their actions (probably by deleting them from the vector)
    //the do while loop will comprise of functions from betting rounds

    //after the loop we'll create a file comprised of cool information
} //main program