#include "fight.h"
#include <stdlib.h>
#include <stdio.h>
#include "parser.h"
#include "constants.h"
#include <string.h>



#include "utils.h"
void start_fight(GameState* game_state, Entity* player_entity, Entity* monster_entity) {
	//restore_terminal();
	clear_screen();

	char* art;
	FILE* file = fopen("assets/monster_art.txt", "r");
	if (file != NULL) {
		art = get_string_from_file(file);
	}
	else {
		char placeholder[MAX_TOKEN_LENGTH] = "NoImage\n";
		art = calloc(MAX_TOKEN_LENGTH, sizeof(char));
		strcpy(art, placeholder);
	}

	int selected = 0;
	FightMenu fight_menu = FIGHT_MENU_MAIN;

	uint8_t running = TRUE;
	while (running) {
		//1. Ввод
		char key = read_key();
		if (key == 'r' || key == 'R') clear_screen();
		if (key == 'q' || key == 'Q') running = FALSE;

		
		if (key == 'd' || key == 'D') {
			switch (fight_menu) {
			case FIGHT_MENU_MAIN:
				selected += 1;
				selected %= 4;
				emit_beep(680);
				break;
			}
		}
		if (key == 'a' || key == 'A') {
			switch (fight_menu) {
			case FIGHT_MENU_MAIN:
				selected -= 1;
				selected = (selected + 4) % 4;
				emit_beep(680);
				break;
			}
		}

		if (key == 'x' || key == 'X') {
			emit_beep(580);
			fight_menu = FIGHT_MENU_MAIN;
			
		}
		if (key == 'z' || key == 'Z') {
			switch (fight_menu) {
			case FIGHT_MENU_MAIN:
				emit_beep(880);
				fight_menu = selected + 1;
				break;
			case FIGHT_MENU_FIGHT:
				emit_beep(1000);
				emit_beep(1200);
				emit_beep(800);
				emit_beep(400);
				emit_beep(200);
				EA_attacks_EB(player_entity, monster_entity);
				break;
			}
		}

		//2. Отрисовка
		printf("\033[H%s\n\n", art);

		switch (fight_menu) {
		case FIGHT_MENU_MAIN:
			printf("\n                КТОТАКОПС преграждает вам путь!\n\n");
			break;
		case FIGHT_MENU_FIGHT:
			printf("\n              \033[31m♥\033[0m КТОТАКОПС ");
			for (int i = 1; i <= 10; i++)
			{
				if ((float)(i) / 10.0 <= (float)monster_entity->hp / (float)monster_entity->max_hp)
					printf(COLOR_DARK_GREEN "█");
				else
					printf(COLOR_DARK_RED "█");
			}
			printf(COLOR_RESET "                                                \n\n");
			break;
		default:
			printf("\n	                                                        \n");
			printf("	                                                        \n");
			break;
		}

		printf("	%s  УР %d   ОЗ ", game_state->player->username, game_state->player->lv);
		for (int i = 1; i <= 10; i++)
		{
			if ((float)(i) / 10.0 <= (float)game_state->player->hp / (float)game_state->player->max_hp)
				printf(COLOR_DARK_YELLOW "█");
			else
				printf(COLOR_DARK_RED "█");
		}
		printf(COLOR_RESET " ");
		print_colored_fraction(game_state->player->hp, (float)game_state->player->max_hp);
		printf(COLOR_RESET "\n");
		
		if (fight_menu == FIGHT_MENU_MAIN)
		switch (selected) {
		case 0:
			printf(COLOR_YELLOW "	___________"  COLOR_ORANGE "    ____________" "    ___________" "    ____________\n");
			printf(COLOR_YELLOW "	| \033[31m♥\033[93m БИТВА |"  COLOR_ORANGE "    |   ЗАЩИТА |" "    |   МАГИЯ |" "    |   ПОЩАДА |\n");
			printf(COLOR_YELLOW "	‾‾‾‾‾‾‾‾‾‾‾"  COLOR_ORANGE "    ‾‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		case 1:
			printf(COLOR_ORANGE "	___________"  COLOR_YELLOW "    ____________" COLOR_ORANGE "    ___________" "    ____________\n");
			printf(COLOR_ORANGE "	|   БИТВА |"  COLOR_YELLOW "    | \033[31m♥\033[93m ЗАЩИТА |" COLOR_ORANGE "    |   МАГИЯ |" "    |   ПОЩАДА |\n");
			printf(COLOR_ORANGE "	‾‾‾‾‾‾‾‾‾‾‾"  COLOR_YELLOW "    ‾‾‾‾‾‾‾‾‾‾‾‾" COLOR_ORANGE "    ‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		case 2:
			printf(COLOR_ORANGE "	___________" "    ____________" COLOR_YELLOW "    ___________" COLOR_ORANGE "    ____________\n");
			printf(COLOR_ORANGE "	|   БИТВА |" "    |   ЗАЩИТА |" COLOR_YELLOW "    | \033[31m♥\033[93m МАГИЯ |" COLOR_ORANGE "    |   ПОЩАДА |\n");
			printf(COLOR_ORANGE "	‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾" COLOR_YELLOW "    ‾‾‾‾‾‾‾‾‾‾‾" COLOR_ORANGE "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		case 3:
			printf(COLOR_ORANGE "	___________" "    ____________" "    ___________" COLOR_YELLOW "    ____________\n");
			printf(COLOR_ORANGE "	|   БИТВА |" "    |   ЗАЩИТА |" "    |   МАГИЯ |" COLOR_YELLOW "    | \033[31m♥\033[93m ПОЩАДА |\n");
			printf(COLOR_ORANGE "	‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾" COLOR_YELLOW "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		}
		else
		switch (selected) {
		case 0:
			printf(COLOR_YELLOW "	___________"  COLOR_ORANGE "    ____________" "    ___________" "    ____________\n");
			printf(COLOR_YELLOW "	|   БИТВА |"  COLOR_ORANGE "    |   ЗАЩИТА |" "    |   МАГИЯ |" "    |   ПОЩАДА |\n");
			printf(COLOR_YELLOW "	‾‾‾‾‾‾‾‾‾‾‾"  COLOR_ORANGE "    ‾‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		case 1:
			printf(COLOR_ORANGE "	___________"  COLOR_YELLOW "    ____________" COLOR_ORANGE "    ___________" "    ____________\n");
			printf(COLOR_ORANGE "	|   БИТВА |"  COLOR_YELLOW "    |   ЗАЩИТА |" COLOR_ORANGE "    |   МАГИЯ |" "    |   ПОЩАДА |\n");
			printf(COLOR_ORANGE "	‾‾‾‾‾‾‾‾‾‾‾"  COLOR_YELLOW "    ‾‾‾‾‾‾‾‾‾‾‾‾" COLOR_ORANGE "    ‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		case 2:
			printf(COLOR_ORANGE "	___________" "    ____________" COLOR_YELLOW "    ___________" COLOR_ORANGE "    ____________\n");
			printf(COLOR_ORANGE "	|   БИТВА |" "    |   ЗАЩИТА |" COLOR_YELLOW "    |   МАГИЯ |" COLOR_ORANGE "    |   ПОЩАДА |\n");
			printf(COLOR_ORANGE "	‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾" COLOR_YELLOW "    ‾‾‾‾‾‾‾‾‾‾‾" COLOR_ORANGE "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		case 3:
			printf(COLOR_ORANGE "	___________" "    ____________" "    ___________" COLOR_YELLOW "    ____________\n");
			printf(COLOR_ORANGE "	|   БИТВА |" "    |   ЗАЩИТА |" "    |   МАГИЯ |" COLOR_YELLOW "    |   ПОЩАДА |\n");
			printf(COLOR_ORANGE "	‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾‾" "    ‾‾‾‾‾‾‾‾‾‾‾" COLOR_YELLOW "    ‾‾‾‾‾‾‾‾‾‾‾‾\n" COLOR_RESET);
			break;
		}
		
		fflush(stdout);
	}
	//get_confirm();
	//init_terminal();
}