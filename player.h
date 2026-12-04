#ifndef PLAYER_H
#define PLAYER_H

#include "rules.h"

typedef enum { HUMAN, NPC } PlayerType;

typedef struct {
    size_t id;
    char name[32];
    int wins;
    PlayerType type;
    Hand hand;
    bool busted;
    bool stopped;
    Combination declared;
} Player;

void player_init(Player *player, size_t id, const char *name,
                 PlayerType type);
void player_reset_round(Player *player);
void player_destroy(Player *player);

#endif
