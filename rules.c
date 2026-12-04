#include "rules.h"

int hand_score(const Hand *hand) {
    int score = 0;
    int aces = 0;

    for (int i = 0; i < hand->count; i++) {
        Rank rank = hand->cards[i].rank;
        if (rank == ACE) {
            score += 11;
            aces++;
        } else {
            score += rank >= TEN ? 10 : (int)rank;
        }
    }
    while (score > TARGET_SCORE && aces > 0) {
        score -= 10;
        aces--;
    }
    return score;
}

bool hand_is_busted(const Hand *hand) {
    return hand_score(hand) > TARGET_SCORE;
}

Combination detect_combination(const Hand *hand) {
    if (hand->count == 2) {
        if (hand->cards[0].rank == ACE && hand->cards[1].rank == ACE) {
            return GOLDEN;
        }
        if (hand_score(hand) == TARGET_SCORE) {
            return NATURAL;
        }
    }
    if (hand->count == SPECIAL_CARD_COUNT) {
        bool pictures = true;
        for (int i = 0; i < hand->count; i++) {
            if (hand->cards[i].rank < TEN) {
                pictures = false;
            }
        }
        if (pictures) {
            return FIVE_PICTURES;
        }
        if (!hand_is_busted(hand)) {
            return CHARLIE;
        }
    }
    return NO_COMBINATION;
}

HandEvaluation evaluate_hand(const Hand *hand) {
    HandEvaluation result;
    result.score = hand_score(hand);
    result.busted = result.score > TARGET_SCORE;
    result.combination = detect_combination(hand);
    return result;
}

int compare_hands(HandEvaluation first, HandEvaluation second) {
    if (first.combination != second.combination) {
        return first.combination > second.combination ? 1 : -1;
    }
    if (first.combination != NO_COMBINATION) {
        return 0;
    }
    if (first.busted || second.busted) {
        if (first.busted && second.busted) {
            return 0;
        }
        return first.busted ? -1 : 1;
    }
    return (first.score > second.score) - (first.score < second.score);
}

RoundResult determine_result(const Hand *player, const Hand *banker) {
    HandEvaluation first = evaluate_hand(player);
    HandEvaluation second = evaluate_hand(banker);
    if (first.busted && first.combination == NO_COMBINATION) {
        return LOSS;
    }
    int comparison = compare_hands(first, second);
    return comparison > 0 ? WIN : comparison < 0 ? LOSS : DRAW;
}
