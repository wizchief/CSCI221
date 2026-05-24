#include "player.hpp"

#ifndef _WINCHANCE_H_
#define _WINCHANCE_H_

bool c_straight(Card winning[],int RCard_n); //closed straight detection. Prior to creating this winning you need to pass size of winning, and where the index of the cards that come from the hand are
bool o_straight(Card winning[], int RCard_n); //open straight detection
int overcard(Card winning[], int RCard_n); //this checks for overcards
bool flush_draw(Card winning [], int RCard_n); //flush draw detection
int pair_check(Card winning [], int RCard_n); //detects pairs for winchacne. can return 0, 1 or 2 
int outs(Card winning[], int RCard_n); //this is where outs is finally figured out. If I find time for wetness/dry it'd need to be a parameter
float preflop(Player player,int player_amount); //reads info off prefold to determine equity

#endif