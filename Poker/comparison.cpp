/*

Author: Oche Tony Ali and Nolan Nelson
    Specifically, Tony did most of everything however Nolan provided the basis for the "winner" function
Date: May 2026
Purpose: This file does checking for all kinds of the hands you can have in poker and as well doubly tells a player if they have a winning hand unique to themself if mid round)
and lastly tells you who won

*/

#include "card.hpp"
#include "deck.hpp"
#include "river.hpp"
#include "player.hpp"
#include <vector>
#include <iostream>

using namespace std;

int straight(Card winning [], int RCard_n, bool mid_round){
    int highest = 0;
    int highest_alternate = 0;
    int streak = 1; //the first card should always be a part of the streak
    bool marked = false;
    
    for(int i=0;i<RCard_n+1;i++){
        int current = winning[i+1].getRank();
        int previous = winning[i].getRank();
        if((current-previous)==1){ //this checks if the straight has continued and adds to the streak
            streak++;
            if(winning[current].getMark() || winning[previous].getMark()){
                marked=true;
            }
        }else if((current-previous)>1){ //if its not a zero gap (aka greater than 1), the streak gets reset
            streak = 1;
            marked = false;
        }
        if(mid_round && marked){
            if((streak>4)){ //this ensures the highest valued straight is valued assuming 2+ straights are made with one hand
                highest=current;
            }
        }else if(!mid_round){
            if((streak>4)){ //this ensures the highest valued straight is valued assuming 2+ straights are made with one hand
                highest=current;
            }
        }
    }
    if(winning[RCard_n+1].getRank()==14){ //accounts for straights being able to have ACE as 1 or 14
        int alternate[RCard_n+2];
        alternate[0]=1;
        streak = 1;
        marked=false;
        for(int i=0;i<RCard_n+1;i++){
            alternate[i+1]=winning[i].getRank();
            int current = alternate[i+1];
            int previous = alternate[i];
            if((current-previous)==1){
                streak++;
            }else if((current-previous)>1){
                streak = 1;
            }
            if(mid_round && marked){
                if((streak>4)){ //this ensures the highest valued straight is valued assuming 2+ straights are made with one hand
                    highest_alternate=current;
            }
            }else if(!mid_round){
                if((streak>4)){ //this ensures the highest valued straight is valued assuming 2+ straights are made with one hand
                    highest_alternate=current;
            }
        }
        }
    }
    if(highest_alternate>highest){
        return (4*1000 + highest_alternate); //the 500 indicated a straight win and the highest is for a tie break
    } else if(highest>highest_alternate){
        return (4*1000 + highest);
    }else{
        return 0;
    }
}
int flush(Card winning [], int RCard_n, bool mid_round){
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
                c++;
                if(winning[i].getMark()){
                    c_mark=true;
                }
                break;
            case 'D':   
                d++;
                if(winning[i].getMark()){
                    d_mark=true;
                }
                break;
            case 'H':
                h++;
                if(winning[i].getMark()){
                    h_mark=true;
                }
                break;
            case 'S':
                s++;
                if(winning[i].getMark()){
                    s_mark=true;
                }
                break;
        }
    }
    if(mid_round){
        if(c>=4 && c_mark){
            return 5001;
      }
        if(d>=4 && d_mark){
            return 5002; 
        }
        if(h>=4 && h_mark){
            return 5003; 
        }
        if(s>=4 && s_mark){
            return 5004;
        }
    }else{
        if(c>=5){
            return 5001; //5xxx indicates flush, 01 incidates Clubs. The 01 IS not used for tie breaker
        }
        if(d>=5){
            return 5002; //02 is diamonds
        }
        if(h>=5){
            return 5003; //03 is hearts
        }
        if(s>=5){
            return 5004; //04 is spades
        }
    }
    return 0;
}
int checkPair(Card winning [], int RCard_n, bool mid_round){ //Changed because pair is a C++ built in STD:: function
    int frequency[15]={0}; //holds the frequency of each ranking showing up. I made it large than necessary for convenience sake
    bool frequency_mark[15]={0};
    int pair=0; //dictates amount of pairs
    int pair2=0; 
    int set=0;
    int quad=0;
    for (int i=0; i<RCard_n+2; i++){
        frequency[winning[i].getRank()]++;
        if(!mid_round){
            frequency_mark[winning[i].getRank()]=true;
        }else if(winning[i].getMark()){
            frequency_mark[winning[i].getRank()]=true;
        }
    }
    for (int i=2; i<15; i++){
        switch (frequency[i]){
            case 4:
                if(frequency_mark[i]){
                    quad=i; //done like this for sake of tie breakers
                }
                break;
            case 3:
                if(frequency_mark[i]){
                    set=i; //done like this for sake of tie breakers
                }
                break;
            case 2:
                if(frequency_mark[i]){
                    if(pair==0){
                        pair=i;
                    } else {
                        pair2=pair;
                        pair=i;
                    }
                }
                break;
        }
    }
    if(quad!=0){
        return (7*1000 + quad);
    }
    if(set!=0 && pair !=0){
        return (6*1000 + (15*set) + pair);
    }
    if(set!=0){
        return (3*1000+set); 
    }
        if(pair!=0 && pair2!=0){
            return ((2*1000)+(15*pair) + pair2);
        }
    if(!mid_round){
        if(pair!=0){
            return (1000 + pair);
        }
    }
    return 0;
}

bool overCardPair(Card winning [], int RCard_n, bool mid_round){ //unlike the pair above this, is solely for bot behavior however I didnt want to seperate it from the rest
    if(mid_round==false){
        return 0; //this isn't useful but you shouldn't be using this function if mid_round is false
    }
    int hand[2];
    int community[RCard_n];
    int j=0;
    int k=0;
    bool markbool=true;
    bool pairbool=false;
    int total=0;
    for(int i=0; i<RCard_n; i++){
        if(winning[i].getMark()){
            hand[j] = winning[i].getRank();
        } else{
            community[k] = winning[i].getRank();
            k++;
        }
    }
    for(int i=0;i<2;i++){
        for(int j=0 ; j<(RCard_n-2); j++){
            if(hand[i]>community[j] && markbool){
                markbool=true;
            }else if(hand[i]==community[j]){
                pairbool=true;
                markbool=true;
            }
            else{
                markbool=false;
            }
        }
        if(markbool && pairbool){
            total++;
        }
        pairbool=false;
    }

    return total > 0;
}

int highCard(Card winning[], int RCard_n, bool mid_round){
    if(mid_round){
        return 0; //once again this isn't one you should use midround so return 0
    }
    int high = 0;
    int nexthigh = 0;

    //goes through all 7 cards and finds the highest rank
    for(int i = 0; i < (RCard_n+2); i++){
        if(winning[i].getRank() > high){
            nexthigh = high;
            high = winning[i].getRank();
        }
    }

    return ((15*high) + nexthigh); //WHAT HIGH RETURNS IS NOT THE VALUE OF THE HIGHEST CARD. THAT CAN BE FOUND BE /15
}

int straightFlush(Card winning[], int RCard_n, bool mid_round){ //includes royal flush
    char type_flush;
    switch(flush(winning, RCard_n, mid_round)%5000){
        case 0:
            return 0;
            break;
        case 1:
            type_flush = 'C';
            break;
        case 2:
            type_flush = 'D';
            break;
        case 3:
            type_flush = 'H';
            break;
        case 4:
            type_flush = 'S';
            break;
    }

    vector <Card> modified_winning;
    for(int i = 0; i<7; i++){
        if(winning[i].getSuit()==type_flush){
           modified_winning.push_back(winning[i]); //only cards that match the flush get put in
        }
    }

    for(int i=(modified_winning.size()-1); i<7; i++){
        modified_winning.push_back(Card(0, 'B')); //pushes blank card
    }

    copy(modified_winning.begin(), modified_winning.end(), winning);

    if((straight(winning, RCard_n, mid_round)/1000)!=0){
        if(straight(winning, RCard_n, mid_round)%1000==14){
            return 9999; //the royal flush number
        }else{
            return 8000+(straight(winning, RCard_n, mid_round)%1000);
        }
    }
    return 0; //close but no dice lol
}


void combineHand(Player player, River river, Card winning[7]){
    //puts the player's 2 cards into the first 2 spots
    winning[0] = player.getCard(0);
    winning[1] = player.getCard(1);

    //puts the 5 river cards into spots 2 through 6
    for(int i = 0; i < 5; i++){
        winning[i + 2] = river.getCard(i);
    }
}

//This was a test function, we do not need this anymore

/*
void printHighCardWinner(Player player, Player bot, River river){ //(WE NEED TO DISCUSS THIS. I HAVE AN IDEA FOR BETTER IMPLEMENTATION)
    Card playerWinning[7]; //holds player's 2 cards plus river
    Card botWinning[7];    //holds bot's 2 cards plus river

    combineHand(player, river, playerWinning);
    combineHand(bot, river, botWinning);

    int playerHigh = highCard(playerWinning);
    int botHigh = highCard(botWinning);

    cout << endl;
    cout << "Player high card: " << playerHigh << endl;
    cout << "Bot high card: " << botHigh << endl;

    if(playerHigh > botHigh){
        cout << "Player wins by high card!" << endl;
    }
    else if(botHigh > playerHigh){
        cout << "Bot wins by high card!" << endl;
    }
    else{
        cout << "Tie by high card." << endl;
    }
}

*/


int Winner(vector<Player> &final_players){ //finalized version of winner. Makes final players only hold the winner
    int scores[final_players.size()];

    for(int i = 0; i < final_players.size(); i++){
        scores[i] = 0;

        for(int j = 0; j <= 4; j++){
            switch(j){
                case 0:
                    scores[i] = highCard(final_players[i].getWinning(),5,false);
                    break;

                case 1:
                    if(checkPair(final_players[i].getWinning(),5,false)>scores[i]){
                        scores[i] = checkPair(final_players[i].getWinning(),5,false);
                    }
                    break;

                case 2:
                    if(straight(final_players[i].getWinning(),5,false)>scores[i]){
                        scores[i] = straight(final_players[i].getWinning(),5,false);
                    }
                    break;

                case 3:
                    if(flush(final_players[i].getWinning(),5,false)>scores[i]){
                        scores[i] = flush(final_players[i].getWinning(),5,false);
                    }
                    break;

                case 4:
                    if(straightFlush(final_players[i].getWinning(),5,false)>scores[i]){
                        scores[i] = straightFlush(final_players[i].getWinning(),5,false);
                    }
                    break;
            }
        } 
    }

    int highest_score=scores[0];
    vector <int> winners={0}; //ideally there's only one winner... however these deals with multiple winners

    for(int i = 1; i < final_players.size(); i++){
        if(scores[i]>highest_score){
            highest_score=scores[i];
            winners.clear(); //this line and the next resets winners then sets it to be the position of the current winner
            winners.push_back(i);
        }
        else if(highest_score==scores[i]){
            winners.push_back(i); //winners goes uncleared and we have multiple winners... ugh
        }
    }

    cout << endl;

    if(winners.size()==1){ //this is for single winners
        cout << final_players[winners[0]].getName() << " wins by means of ";
    }

    if(winners.size()>1){ //this is for ties
        for(int i = 0; i<winners.size(); i++){
            if((winners.size()-i)==1){
                cout << "and " << final_players[winners[i]].getName() << " tied by means of ";
            }
            else{
                cout << final_players[winners[i]].getName() << ", ";
            }
        }
    }

    switch(highest_score/1000){
        case 0:
            cout << "high card.\n";
            break;

        case 1:
            cout << "pair.\n";
            break;

        case 2:
            cout << "two pair.\n";
            break;

        case 3:
            cout << "three of a kind.\n";
            break;

        case 4:
            cout << "straight.\n";
            break;

        case 5:
            cout << "flush.\n";
            break;

        case 6:
            cout << "full house.\n";
            break;

        case 7:
            cout << "four of a kind.\n";
            break;

        case 8:
            cout << "straight flush.\n";
            break;

        case 9:
            cout << "ROYAL FLUSH!!!! This has a 0.000154 percent chance of happening. Congratulations!\n";
            break;
    }

    return highest_score;
}

int Winner_alt(vector<Player*> &final_players){ //finalized version of winner. Makes final players only hold the winner
    int scores[final_players.size()];
    for(int i = 0; i < final_players.size(); i++){
        scores[i] = 0;

        for(int j = 0; j <= 4; j++){
            switch(j){
                case 0:
                    scores[i] = highCard(final_players[i]->getWinning(),5,false);
                    break;

                case 1:
                    if(checkPair(final_players[i]->getWinning(),5,false)>scores[i]){
                        scores[i] = checkPair(final_players[i]->getWinning(),5,false);
                    }
                    break;

                case 2:
                    if(straight(final_players[i]->getWinning(),5,false)>scores[i]){
                        scores[i] = straight(final_players[i]->getWinning(),5,false);
                    }
                    break;

                case 3:
                    if(flush(final_players[i]->getWinning(),5,false)>scores[i]){
                        scores[i] = flush(final_players[i]->getWinning(),5,false);
                    }
                    break;

                case 4:
                    if(straightFlush(final_players[i]->getWinning(),5,false)>scores[i]){
                        scores[i] = straightFlush(final_players[i]->getWinning(),5,false);
                    }
                    break;
            }
        } 
    }
    int highest_score=scores[0];
    vector <Player*> winners={final_players[0]}; //ideally there's only one winner... however these deals with multiple winners

    for(int i = 1; i < final_players.size(); i++){
        if(scores[i]>highest_score){
            highest_score=scores[i];
            winners.clear(); //this line and the next resets winners then sets it to be the position of the current winner
            winners.push_back(final_players[i]);
        }
        else if(highest_score==scores[i]){
            winners.push_back(final_players[i]); //winners goes uncleared and we have multiple winners... ugh
        }
    }
    final_players=winners;

    cout << endl;

    if(winners.size()==1){ //this is for single winners
        cout << winners[0]->getName() << " wins by means of ";
    }

    if(winners.size()>1){ //this is for ties
        for(int i = 0; i<winners.size(); i++){
            if((winners.size()-i)==1){
                cout << "and " << winners[i]->getName() << " tied by means of ";
            }
            else{
                cout << winners[i]->getName() << ", ";
            }
        }
    }

    switch(highest_score/1000){
        case 0:
            cout << "high card.\n";
            break;

        case 1:
            cout << "pair.\n";
            break;

        case 2:
            cout << "two pair.\n";
            break;

        case 3:
            cout << "three of a kind.\n";
            break;

        case 4:
            cout << "straight.\n";
            break;

        case 5:
            cout << "flush.\n";
            break;

        case 6:
            cout << "full house.\n";
            break;

        case 7:
            cout << "four of a kind.\n";
            break;

        case 8:
            cout << "straight flush.\n";
            break;

        case 9:
            cout << "ROYAL FLUSH!!!! This has a 0.000154 percent chance of happening. Congratulations!\n";
            break;
    }

    return highest_score;
}
//another test function, do not need

/*

int scoreHand(Card winning[7]){
    int pairScore = checkPair(winning);      //checks pair, two pair, three of a kind, etc.

    if(pairScore != 0){
        return pairScore;               //if there is a pair-type hand, use that score
    }

    return highCard(winning);           //if no pair, use high card
}

*/

//test function

/*

void printSimpleWinner(Player player, Player bot, River river){
    Card playerWinning[7];              //player's 2 cards plus river
    Card botWinning[7];                 //bot's 2 cards plus river

    combineHand(player, river, playerWinning);
    combineHand(bot, river, botWinning);

    int playerScore = scoreHand(playerWinning);
    int botScore = scoreHand(botWinning);

    cout << endl;
    cout << "Player score: " << playerScore << endl;
    cout << "Bot score: " << botScore << endl;

    if(playerScore > botScore){
        cout << "Player wins!" << endl;
    }
    else if(botScore > playerScore){
        cout << "Bot wins!" << endl;
    }
    else{
        cout << "Tie." << endl;
    }
}

*/