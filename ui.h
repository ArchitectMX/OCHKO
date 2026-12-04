#ifndef UI_H
#define UI_H

#include "game.h"

void print_card(Card card);
void print_hand(const Hand *hand);
void print_player(const Player *player, bool show_cards);
void print_table(const Game *game, bool show_cards);
void print_result(const Player *player, RoundResult result);
const char *combination_name(Combination combination);
bool read_action(Action *action);
void print_winner(const Player *player);

#endif
