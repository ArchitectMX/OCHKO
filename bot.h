#ifndef BOT_H
#define BOT_H

#include "player.h"

typedef enum { HIT = 1, STAND, SHUFFLE, DECLARE } Action;

Action bot_choose_action(const Player *player);

#endif
