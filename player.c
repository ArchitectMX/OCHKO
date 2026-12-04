#include "player.h"

#include <stdio.h>

void player_init(Player *player, size_t id, const char *name,
                 PlayerType type) {
    *player = (Player){0};
    player->id = id;
    snprintf(player->name, sizeof(player->name), "%s", name);
    player->type = type;
    hand_init(&player->hand);
}

void player_reset_round(Player *player) {
    hand_clear(&player->hand);
    player->busted = false;
    player->stopped = false;
    player->declared = NO_COMBINATION;
}

void player_destroy(Player *player) {
    hand_destroy(&player->hand);
    *player = (Player){0};
}
