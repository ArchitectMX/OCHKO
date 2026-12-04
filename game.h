#ifndef GAME_H
#define GAME_H

#include "bot.h"

typedef enum { ROUND_DONE, ROUND_TURNS, ROUND_EARLY, ROUND_REVEAL } RoundState;

typedef enum { CARD_OK, DECK_EMPTY, CARD_ERROR } DrawStatus;

typedef struct {
    Player *players;
    int count_players;
    Deck deck;
    RoundState state;
    int round;
} Game;

int game_init(Game *game, int count_players);
bool deal_initial_cards(Game *game);
bool check_early_victory(Game *game, Player *player);
void reveal_hands(Game *game);
bool is_round_over(const Game *game);
bool game_play_round(Game *game);
void game_destroy(Game *game);
int find_round_winner(const Game *game);

#endif
