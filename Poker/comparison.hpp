#include "player.hpp"
#include <vector>

#ifndef _COMPARISON_H_
#define _COMPARISON_H_

int straight(Card winning [], int RCard_n, bool mid_round);
int flush(Card winning [], int RCard_n, bool mid_round);
int checkPair(Card winning [], int RCard_n, bool mid_round); //Changed because pair is a C++ built in STD:: function
bool overCardPair(Card winning [], int RCard_n, bool mid_round); //unlike the pair above this, is solely for bot behavior however I didnt want to seperate it from the rest
int highCard(Card winning[], int RCard_n, bool mid_round);
int straightFlush(Card winning[], int RCard_n, bool mid_round); //includes royal flush
void combineHand(Player player, River river, Card winning[7]);
int Winner(std::vector<Player> &final_players); //(Tony's version of presenting a winner. Based of Nolan's original work to find winner). This still needs to use some new keywords to pass cool info
int Winner_alt(std::vector<Player*> &final_players);
#endif