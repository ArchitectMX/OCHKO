#include "game.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    puts("Добро пожаловать в игру 21. Введите количество игроков:");
    int count_players; 
    int ch;
    
    if (scanf("%d", &count_players) != 1) {
        return 1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {}

    if (count_players < 1) {
        fputs("Должен быть хотя бы один игрок\n", stderr);
        return 1;
    } else if (count_players > 5) {
        fputs("Игроков должно быть не больше 5\n", stderr);
        return 1;
    }

    Game game;
    if (game_init(&game, count_players) != 0) {
        fputs("Не удалось создать игру\n", stderr);
        return 1;
    }
    
    srand((unsigned)time(NULL));
    // srand(33);

    if (!game_play_round(&game)) {
            fputs("Ошибка раунда. Игра остановлена\n", stderr);
            return 1;
        }
    puts("Игра окончена");
    game_destroy(&game);
    return 0;
}
