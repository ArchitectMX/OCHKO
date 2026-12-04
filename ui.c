#include "ui.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

const char *combination_name(Combination combination) {
    switch (combination) {
    case GOLDEN: return "золотое очко";
    case NATURAL: return "натуральное очко";
    case FIVE_PICTURES: return "пять картинок";
    case CHARLIE: return "пятёрка Чарли";
    default: return "нет комбинации";
    }
}

void print_card(Card card) {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "В", "Д", "К", "Т"};
    const char *suits[] = {"треф", "бубен", "червей", "пик"};
    printf("[%s %s]", ranks[card.rank - TWO], suits[card.suit]);
}

void print_hand(const Hand *hand) {
    for (int i = 0; i < hand->count; i++) {
        print_card(hand->cards[i]);
        putchar(' ');
    }
    if (hand->count == 0) {
        printf("пусто ");
    }
    HandEvaluation result = evaluate_hand(hand);
    printf("| очки: %d", result.score);
    if (result.combination != NO_COMBINATION) {
        printf(" | %s", combination_name(result.combination));
    } else if (result.busted) {
        printf(" | перебор");
    }
    putchar('\n');
}

void print_player(const Player *player, bool show_cards) {
    printf("%s: ", player->name);
    if (show_cards || player->type == HUMAN) {
        print_hand(&player->hand);
    } else {
        printf("Карт: %d", player->hand.count);
        putchar('\n');
    }
}

void print_table(const Game *game, bool show_cards) {
    printf("\nРаунд %d.\n", game->round);
    for (int i = 0; i < game->count_players; i++) {
        print_player(&game->players[i], show_cards);
    }
}

void print_result(const Player *player, RoundResult result) {
    const char *names[] = {"проигрыш", "ничья", "победа"};
    printf("%s: %s", player->name, names[result]);
}

bool read_action(Action *action) {
    char line[128];
    while (true) {
        printf("1 — взять, 2 — остановиться, 3 - перемешать, 4 — объявить: ");
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return false;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            puts("Слишком длинный ввод.");
            continue;
        }

        const char *input = line;
        while (isspace((unsigned char)*input)) {
            input++;
        }
        if (*input >= '0' && *input <= '9') {
            int number = *input - '0';
            input++;
            while (isspace((unsigned char)*input)) {
                input++;
            }
            if (*input == '\0' && number >= HIT && number <= DECLARE) {
                *action = (Action)number;
                return true;
            }
        }
        printf("Введите целое число от %d до %d.\n", HIT, DECLARE);
    }
}

void print_winner(const Player *player) {
    printf("Победитель раунда — %s. Всего побед: %d.\n",
           player->name, player->wins);
}

