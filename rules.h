#ifndef RULES_H
#define RULES_H

#include "cards.h"

enum { TARGET_SCORE = 21, SPECIAL_CARD_COUNT = 5 };

typedef enum {
    NO_COMBINATION, CHARLIE, FIVE_PICTURES, NATURAL, GOLDEN
} Combination;

typedef enum { LOSS, DRAW, WIN } RoundResult;

typedef struct {
    int score;
    Combination combination;
    bool busted;
} HandEvaluation;

int hand_score(const Hand *hand);
bool hand_is_busted(const Hand *hand);
Combination detect_combination(const Hand *hand);
HandEvaluation evaluate_hand(const Hand *hand);
int compare_hands(HandEvaluation first, HandEvaluation second);
RoundResult determine_result(const Hand *player, const Hand *banker);

#endif
