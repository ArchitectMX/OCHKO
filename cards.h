#ifndef CARDS_H
#define CARDS_H

#include <stdbool.h>
#include <stddef.h>

enum { DECK_SIZE = 52, SUIT_COUNT = 4, RANK_COUNT = 13 };

typedef enum {
    TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE
} Rank;

typedef enum { CLUBS, DIAMONDS, HEARTS, SPADES } Suit;

typedef struct {
    Rank rank;
    Suit suit;
} Card;

typedef struct {
    Card *cards;
    int count;
    int next;
} Deck;

typedef struct {
    Card *cards;
    int count;
    int capacity;
} Hand;

bool deck_init(Deck *deck);
void deck_shuffle(Deck *deck);
bool deck_draw(Deck *deck, Card *card);
void deck_destroy(Deck *deck);
void hand_init(Hand *hand);
bool hand_add(Hand *hand, Card card);
void hand_clear(Hand *hand);
void hand_destroy(Hand *hand);

#endif
