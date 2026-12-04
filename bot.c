#include "bot.h"

Action bot_choose_action(const Player *player) {
    HandEvaluation hand = evaluate_hand(&player->hand);
    if (hand.combination != NO_COMBINATION) {
        return DECLARE;
    }
    return !hand.busted ? HIT : STAND;
}
