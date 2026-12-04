#include "game.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>

static DrawStatus give_card(Game *game, Player *player) {
    Card card;
    if (!deck_draw(&game->deck, &card)) {
        return DECK_EMPTY;
    }
    if (!hand_add(&player->hand, card)) {
        game->deck.next--;
        return CARD_ERROR;
    }
    player->busted = hand_is_busted(&player->hand);
    return CARD_OK;
}

int find_round_winner(const Game *game) {
    int winner = -1;
    int best_score = 0;
    
    for (int i = 0; i < game->count_players; i++) {
        Player *player = &game->players[i];

        if (player->busted) { continue; }

        int score = hand_score(&player->hand);
        if (winner == -1 || score > best_score) {
            winner = i;
            best_score = score;
        }
    }

    return winner;
}

int game_init(Game *game, int count_players) {
    *game = (Game){0};
    game->count_players = count_players;
    game->players = calloc(game->count_players, sizeof(*game->players));
    if (game->players == NULL) {
        game_destroy(game);
        return 1;
    }
    for (int i=0; i<count_players; i++) {
        switch (i)
        {
        case 0:
            player_init(&game->players[i], i, "ВЫ", HUMAN);
            break;
        
        default:
            player_init(&game->players[i], i, "БОТ", NPC);
            break;
        }
    } 
    if (deck_init(&game->deck) != 0) {
        game_destroy(game);
        return 1;
    }
    return 0;
}

bool deal_initial_cards(Game *game) {
    for (int card = 0; card < 2; card++) {
        for (int i = 0; i < game->count_players; i++) {
            if (give_card(game, &game->players[i]) != CARD_OK) {
                return false;
            }
        }
    }
    return true;
}

bool check_early_victory(Game *game, Player *player) {
    if (game->state != ROUND_TURNS || player->declared == NO_COMBINATION ||
        player->declared != detect_combination(&player->hand)) {
        return false;
    }
    game->state = ROUND_EARLY;
    return true;
}

bool play_player_turn(Game *game, Player *player) {
    while (!player->stopped && game->state == ROUND_TURNS) {
        HandEvaluation hand = evaluate_hand(&player->hand);
        Action action;
        
        if (hand.combination == CHARLIE) {
            action = DECLARE;
        } else if (hand.busted && hand.combination == NO_COMBINATION) {
            player->stopped = true;
            break;
        } else if (player->type == HUMAN) {
            if (!read_action(&action)) {
                action = STAND; 
            }
        } else {
            action = bot_choose_action(player);
        }

        if (action == DECLARE) {
            player->declared = hand.combination;
            if (check_early_victory(game, player)) {
                player->wins++;
                return true;
            }
            puts("Сейчас объявить победу нельзя.");
        } else if (action == STAND) {
            player->stopped = true;
        } else if (hand.busted) {
            puts("При переборе добор недоступен. Можно остановиться или объявить комбинацию.");
        } else if (action == SHUFFLE) {
            
        } else {
            DrawStatus status = give_card(game, player);
            if (status == CARD_ERROR) {
                return false;
            }
            if (status == DECK_EMPTY) {
                puts("Колода закончилась. Участник останавливается.");
                player->stopped = true;
            }
            if (player->type == HUMAN && status == CARD_OK) {
                print_player(player, true);
            }
        }
    }
    return true;
}

void reveal_hands(Game *game) {
    if (game->state == ROUND_TURNS) {
        game->state = ROUND_REVEAL;
    }
    print_table(game, true);
}

bool is_round_over(const Game *game) {
    return game->state != ROUND_TURNS;
}

bool game_play_round(Game *game) {
    for (int i = 0; i < game->count_players; i++) {
        player_reset_round(&game->players[i]);
    }
    deck_shuffle(&game->deck);
    game->round++;

    game->state = ROUND_TURNS;
    if (!deal_initial_cards(game)) {
        return false;
    }
    print_table(game, false);

    Player *early_winner = NULL;

    for (int i = 0; i < game->count_players && !is_round_over(game); i++) {
        Player *player = &game->players[i];

        if (!play_player_turn(game, player)) {
            return false;
        }

        if (game->state == ROUND_EARLY) {
            early_winner = player;
        }
    }
    reveal_hands(game);
    
    if (early_winner != NULL) {
        printf("%s: обьявленна комбинация %s.\n", early_winner->name, combination_name(early_winner->declared));
        print_winner(early_winner);
    }

    if (game->state == ROUND_REVEAL) {
        int winner = find_round_winner(game);

        if (winner == -1) {
            puts("Ничья");
        } else {
            Player *player = &game->players[winner];
            player->wins++;
            print_winner(player);
        }
    } 

    game->state = ROUND_DONE;
    return true;
}

void game_destroy(Game *game) {
    if (game->players != NULL) {
        for (int i = 0; i < game->count_players; i++) {
            player_destroy(&game->players[i]);
        }
    }
    free(game->players);
    deck_destroy(&game->deck);
    *game = (Game){0};
}
