.DEFAULT_GOAL := o4ko

ochko: main.c game.c player.c cards.c rules.c bot.c ui.c game.h player.h cards.h rules.h bot.h ui.h 
	clang -std=c23 main.c game.c player.c cards.c rules.c bot.c ui.c -o ochko

.PHONY: o4ko

o4ko: ochko 
	@./ochko
