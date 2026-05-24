#include "player.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

using namespace std;

bool c_straight(Card winning[],int RCard_n){ //closed straight detection. Prior to creating this winning you need to pass size of winning, and where the index of the cards that come from the hand are
    int streak = 1;
    bool gap = false;
    int current;
    int previous;
    int alternate[RCard_n];
    for(int i=1; i<RCard_n; i++){
        current = winning[i].getRank();
        previous = winning[i-1].getRank();
        if((current-previous)==1){ //this checks if the straight has continued and adds to the streak
            streak++;
        }else if(current-previous==2 && !gap){ //if its not a zero gap (aka greater than 1), the streak gets reset
            streak++;
            gap=true;
        }else if(current-previous>1){
            streak = 1;
            gap=false;
        }

        if(streak>3 && gap){ //once it knows there's a closed straight, it goes through all the cards to see if one has been marked otherwise it continues
            for(int j=i;j>(i-streak);j--){
                if(winning[j].getMark()){
                    return true;
                }
            }
        }
    }
    
    if(winning[RCard_n-1].getRank()==14){ //accounts for straights being able to have ACE as 1 or 14
        alternate[0]=1;
        streak = 1;
        gap = false;
        for(int i=0; i<RCard_n-1; i++){
            alternate[i+1]=winning[i].getRank();
            current = alternate[i+1];
            previous = alternate[i];
           if((current-previous)==1){ //this checks if the straight has continued and adds to the streak
            streak++;
        }else if(current-previous==2 && !gap){ //if its not a zero gap (aka greater than 1), the streak gets reset
            streak++;
            gap=true;
        }else if(current-previous>1){
            streak = 1;
            gap=false;
        }

            if(streak>3 && gap){ //checks if there is a streak possible with the gap does it let it continue. I need to include mark chcek here 
                for(int j=i;j>(i-streak);j--){
                    if(winning[j].getMark()){
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
bool o_straight(Card winning[], int RCard_n){ //open straight detection
    int streak = 1;
    int current;
    int previous;
    int alternate[RCard_n];
    for(int i=1; i<RCard_n; i++){
        current = winning[i].getRank();
        previous = winning[i-1].getRank();
        if((current-previous)==1){ //this checks if the straight has continued and adds to the streak
            streak++;
        }else if(current-previous>1){
            streak = 1;
        }
        
        if(streak>3){ //checks if there is a streak possible with the gap does it let it continue. I need to include mark chcek here 
            for(int j=i;j>(i-streak);j--){
                if(winning[j].getMark()){
                    return true;
                }
            }
        }
    }

    if(winning[RCard_n-1].getRank()==14){
        streak = 1;
        alternate[0]=1;
        for(int i=0; i<RCard_n-1; i++){
            alternate[i+1]=winning[i].getRank();
            current = alternate[i+1];
            previous = alternate[i];
           if((current-previous)==1){ //this checks if the straight has continued and adds to the streak
            streak++;
        }else if(current-previous>1){
            streak = 1;
        }

            if(streak>3){ //checks if there is a streak possible with the gap does it let it continue. I need to include mark chcek here
                for(int j=i;j>(i-streak);j--){
                    if(winning[j].getMark()){
                        return true;
                    }
                }
            }
        }
    }
    
    return false;
    
}
int overcard(Card winning[], int RCard_n){ //this checks for overcards
    int hand[2];
    int community[RCard_n];
    int j=0;
    int k=0;
    bool markbool=true;
    int total=0;
    for(int i=0; i<RCard_n+2; i++){
        if(winning[i].getMark()){
            hand[j] = winning[i].getRank();
            j++;
        } else{
            community[k] = winning[i].getRank();
            k++;
        }
    }
    for(int i=0;i<2;i++){
        markbool=true;
        for(int j=0 ; j<(RCard_n); j++){
            if((hand[i]>community[j]) && markbool){
                markbool=true;
            }else{
                markbool=false;
            }
        }
        if(markbool){
            total++;
        }
    }
    return total; //can be 0, 1 or 2 depending on the amount of overcards
}

bool flush_draw(Card winning [], int RCard_n){
    int c = 0;
    int d = 0;
    int h = 0;
    int s = 0;
    bool c_mark=false;
    bool d_mark=false;
    bool h_mark=false;
    bool s_mark=false;
    for(int i=0;i<7;i++){
        switch(winning[i].getSuit()){
            case 'C':
                if(winning[i].getMark()){
                    c_mark=true;
                }
                c++;
                break;
            case 'D':  
                if(winning[i].getMark()){
                    d_mark=true;
                } 
                d++;
                break;
            case 'H':
                if(winning[i].getMark()){
                    h_mark=true;
                }
                h++;
                break;
            case 'S':
                if(winning[i].getMark()){
                    s_mark=true;
                }
                s++;
                break;
        }
    }
    if(c>=4 && c_mark){
        return true; 
    }
    if(d>=4 && d_mark){
        return true; 
    }
    if(h>=4 && h_mark){
        return true; 
    }
    if(s>=4 && s_mark){
        return true;
    }
    return false;
}
int pair_check(Card winning [], int RCard_n){ //can we return 0, 1 or 2 
    int frequency[15]={}; //holds the frequency of each ranking showing up. I made it large than necessary for convenience sake
    bool frequency_mark[15]={}; //mirror version of frequency that gets updated upon a mark shownung
    bool pair=false; //dictates amount of pairs
    bool pair2=false; 
    for (int i=0; i<RCard_n+2; i++){
        frequency[winning[i].getRank()]++;
        if(winning[i].getMark()){
            frequency_mark[winning[i].getRank()]=true;
        }

    }
    for (int i=2; i<15; i++){
        if((frequency[i]>=2) && (frequency_mark[i])){
            if(pair==false){
                pair=true;
            } else{
                pair2=true;

            }
        }
        }
    if ((pair==true) && (pair2==true)){
        return 2; 
    }
    if(pair==true){
        return 1;
    }
    return 0;
}


/*
These are improvements in bot decision making I'm not making time for
int straight_wet(Card community[], int n){ //1 wetness is safe on flop. We are now in 2 pair and lower mode. If level 2 wet on turn its partial safe

}

int flush_wet(Card community[], int n){ //1 wetness is safe on flop. We are now in 2 pair and lower mode. If level 2 wet on turn its partial safe

}
*/

int outs(Card winning[], int RCard_n){ //this is where outs is finally figured out. If I find time for wetness/dry it'd need to be a parameter
    int amount_outs=0;
    if(o_straight(winning, RCard_n) && flush_draw(winning, RCard_n)){
        amount_outs+=15;
    } else if(c_straight(winning, RCard_n) && flush_draw(winning, RCard_n)){
        amount_outs+=12;
    } else if(flush_draw(winning, RCard_n)){
        amount_outs+=9;
    } else if(o_straight(winning, RCard_n)){
        amount_outs+=8;
    } else if(c_straight(winning, RCard_n)){
        amount_outs+=4;
    }

    amount_outs+= 3*overcard(winning, RCard_n); //if the board is wet this is no good
    amount_outs+=2*pair_check(winning, RCard_n); //if the board is wet then the set version is no good

    return amount_outs;
}

float preflop(Player player,int player_amount){
    int suited;
    int hash_number;
    int larger;
    int smaller;
    if(player.getCard(0).getRank()>player.getCard(1).getRank()){
        smaller=player.getCard(0).getRank();
        larger=player.getCard(1).getRank();
    }else{
        smaller=player.getCard(1).getRank();
        larger=player.getCard(0).getRank();
    }
    if(player.getCard(0).getSuit()==player.getCard(1).getSuit()){
        suited=1;
    } else{
        suited=0;
    }

    if(player.getCard(0).getRank()==player.getCard(1).getRank()){
        hash_number=(14-player.getCard(0).getRank())*(14-player.getCard(0).getRank());
    }else{
        hash_number=((14-larger)*(14-larger))+(15-smaller)*2-1+(suited);
    }
    
    ifstream infile;
    infile.open("prefold_data.csv");
    string line;
    for(int i = 0; i<169; i++){ //there should only be 4 lines because there are only 4 settings
        getline(infile, line);
        if(hash_number!=i){
            continue;
        }
		vector<string> preflop_string; // will hold both pieces of category and input
		stringstream ss(line); // create the string stream from the input string
		string piece; // each piece of config input as a string

		while (getline(ss, piece, ',')) {//  break the line into substrings & save in vector
			preflop_string.push_back(piece);
	    }
        return stof(preflop_string[(2*player_amount)]);
    }

    return 0;
        
}


/*

All these functions below are for IF (and this is big IF) find time to write functions that give information to the player

double pair_odds(Card winning[],int n){

}

double dpair_odds(Card winning[],int n){
    
}

double set_odds(Card winning[],int n){
    
}

double straight_odds(Card winning[],int n){
    
}

double flush_odds(Card winning[],int n){
    
}

double full_odds(Card winning[],int n){
    
}

double four_odds(Card winning[],int n){

}
double sflush_odds(Card winning[],int n){
    
}
double royal_odds(Card winning[],int n){
    
}

*/