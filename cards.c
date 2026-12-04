#include "cards.h"

#include <limits.h>
#include <stdlib.h>

bool deck_init(Deck *deck) {
    *deck = (Deck){0};
    deck->cards = malloc(DECK_SIZE * sizeof(*deck->cards));
    if (deck->cards == NULL) {
        return 1;
    }

    for (int suit = CLUBS; suit <= SPADES; suit++) {
        for (int rank = TWO; rank <= ACE; rank++) {
            deck->cards[deck->count++] = (Card){(Rank)rank, (Suit)suit};
        }
    }
    return 0;
}

void deck_shuffle(Deck *deck) {
    deck->next = 0;
    for (size_t i = deck->count; i > 1; i--) {
        unsigned int range = (unsigned int)RAND_MAX + 1U;
        unsigned int limit = range - range % i;
        unsigned int value;
        do {
            value = rand();
        } while (value >= limit);
        size_t j = value % i;
        Card temp = deck->cards[i - 1];
        deck->cards[i - 1] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

bool deck_draw(Deck *deck, Card *card) {
    if (deck->next >= deck->count) {
        return false;
    }
    *card = deck->cards[deck->next++];
    return true;
}

void deck_destroy(Deck *deck) {
    free(deck->cards);
    *deck = (Deck){0};
}

void hand_init(Hand *hand) {
    *hand = (Hand){0};
}

bool hand_add(Hand *hand, Card card) {
    if (hand->count == hand->capacity) {
        if (hand->capacity > INT_MAX / 2) { 
            return false;
        }
        int capacity = hand->capacity == 0 ? 4 : hand->capacity * 2;
        Card *cards = realloc(hand->cards, capacity * sizeof(*cards));
        if (cards == NULL) {
            return false;
        }
        hand->cards = cards;
        hand->capacity = capacity;
    }
    hand->cards[hand->count++] = card;
    return true;
}

void hand_clear(Hand *hand) {
    hand->count = 0;
}

void hand_destroy(Hand *hand) {
    free(hand->cards);
    *hand = (Hand){0};
}
