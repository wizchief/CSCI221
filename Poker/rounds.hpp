#include "player.hpp"
#include <vector>

#ifndef _ROUNDS_H_
#define _ROUNDS_H_

void printMenu(bool cheat);
void printMenu_alt(bool cheat, bool all_out);
int rounds(int round, Player &player, std::vector<Player> &bots, bool cheat); //instead of only knowing the number of players, it gets the bots vector to change bot money
int rounds_alt(int round, Player &player, std::vector<int> active_players, int &pot,int &bet, bool cheat, River river, std::vector<Player> players, Deck* current_deck);
bool allBetMatched(std::vector<int> active_players, std::vector<Player> players, int &bet);

#endif