#include "fight.h"
#include <stdlib.h>
#include <stdio.h>
#include "parser.h"
#include "constants.h"
#include <string.h>
#include "qte.h"


#include "utils.h"
FightResult start_fight(GameState* game_state, Entity* player_entity, Entity* monster_entity) {
	clear_screen();
	FightResult result = FIGHT_RESULT_DEAD;

	Stats* stats = &game_state->player->stats;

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

	uint8_t can_spare = FALSE;
	if ((float)monster_entity->hp / (float)monster_entity->max_hp < 0.3) {
		can_spare = TRUE;
	}
	int snowgrave_left = 0;

	int selected = 0;
	int magic_selected = 0;
	int spare_selected = 0;
	FightMenu fight_menu = FIGHT_MENU_MAIN;
	int fight_menu_label = 0;

	uint8_t need_clear_screen = FALSE;
	uint8_t running = TRUE;
	while (running) {
		//1. Ввод
		char key = read_key();
		if (key == 'r' || key == 'R') clear_screen();

		
		if (key == 'd' || key == 'D') {
			switch (fight_menu) {
			case FIGHT_MENU_MAIN:
				selected += 1;
				selected %= 4;
				emit_beep(680);
				break;
			case FIGHT_MENU_MAGIC:
				magic_selected += 1;
				magic_selected %= 3;
				emit_beep(680);
				break;
			case FIGHT_MENU_SPARE:
				spare_selected += 1;
				spare_selected %= 2;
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
			case FIGHT_MENU_MAGIC:
				magic_selected -= 1;
				magic_selected = (magic_selected + 3) % 3;
				emit_beep(680);
				break;
			case FIGHT_MENU_SPARE:
				spare_selected -= 1;
				spare_selected = (spare_selected + 2) % 2;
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
				need_clear_screen = TRUE;
				float qte_result = start_qte("Проверка на меткость");
				if (qte_result < 0.0) qte_result *= -1;

				if (qte_result > 0.5)
					emit_beep(200);
				else
					emit_beep(800);
				
				if (qte_result < 0.05) {
					emit_beep(1000);
					emit_beep(1200);
					emit_beep(1000);
					emit_beep(1200);
					emit_beep(1000);
					emit_beep(1200);

					sleep_ms(500);
					int dmg = player_attacks_monster(player_entity, monster_entity, player_entity->attack);
					stats->damage_counter += dmg;
					if (stats->max_damage < dmg)
						stats->max_damage = dmg;

					emit_beep(400);

				}
				else if (qte_result < 0.15) {
					emit_beep(1000);
					emit_beep(1200);
					emit_beep(800);
					emit_beep(400);
					emit_beep(800);
					emit_beep(400);

					sleep_ms(500);
					int dmg = player_attacks_monster(player_entity, monster_entity, player_entity->attack / 2);
					stats->damage_counter += dmg;
					if (stats->max_damage < dmg)
						stats->max_damage = dmg;

					emit_beep(400);

				}
				else if (qte_result < 0.5) {
					emit_beep(1000);
					emit_beep(1200);
					emit_beep(800);
					emit_beep(400);
					emit_beep(200);

					sleep_ms(500);
					int dmg =  player_attacks_monster(player_entity, monster_entity, 0);
					stats->damage_counter += dmg;
					if (stats->max_damage < dmg)
						stats->max_damage = dmg;

					emit_beep(400);
					
				}
				else if (qte_result < 1.0) {
					emit_beep(1000);
					emit_beep(1200);
					emit_beep(800);
					emit_beep(400);
					emit_beep(200);

					sleep_ms(500);
					int dmg = player_attacks_monster(player_entity, monster_entity, player_entity->attack / -2);
					stats->damage_counter += dmg;
					if (stats->max_damage < dmg)
						stats->max_damage = dmg;
					emit_beep(400);

				}

				if (monster_entity->hp > 0 && snowgrave_left <= 0) {
					int hurt = monster_attacks_player(player_entity, monster_entity, 0);
					stats->hurt_counter += hurt;
					if (stats->max_hurted < hurt)
						stats->max_hurted = hurt;

					game_state->player->hp = player_entity->hp;
					emit_beep(300);
					emit_beep(500);
					emit_beep(300);
				}
				sleep_ms(250);


				fight_menu = FIGHT_MENU_MAIN;
				if (monster_entity->hp == 0) {
					emit_beep(400);
					emit_beep(200);
					emit_beep(400);
					emit_beep(200);
					emit_beep(400);
					emit_beep(200);
					fight_menu = FIGHT_MENU_VICTORY;
					running = FALSE;
					result = FIGHT_RESULT_VICTORY;
				}

				snowgrave_left--;
				break;

			case FIGHT_MENU_DEFENCE:
				need_clear_screen = TRUE;
				float qte_result2 = start_qte("Проверка на ловкость");
				if (qte_result2 < 0.0) qte_result2 *= -1;

				int additional_defence = 0;
				if (qte_result2 < 0.1) {
					emit_beep(120);
					emit_beep(220);
					emit_beep(120);
					sleep_ms(250);
					emit_beep(320);
					emit_beep(420);
					additional_defence = player_entity->defence;
				}
				else if (qte_result2 < 0.15) {
					emit_beep(120);
					emit_beep(150);
					emit_beep(120);
					sleep_ms(250);
					emit_beep(220);
					emit_beep(320);
					additional_defence = player_entity->defence / 2;
				}
				else if (qte_result2 < 0.5) {
					emit_beep(120);
					emit_beep(100);
					emit_beep(120);
					sleep_ms(250);
					emit_beep(120);
					emit_beep(220);
					additional_defence = 0;
				}
				else if (qte_result2 < 1.0) {
					emit_beep(79);
					emit_beep(100);
					emit_beep(80);
					sleep_ms(250);
					emit_beep(79);
					emit_beep(100);
					emit_beep(80);
					additional_defence = player_entity->defence / -2;
				}
				else {
					emit_beep(79);
					sleep_ms(250);
					emit_beep(80);
					sleep_ms(250);
					emit_beep(79);
					sleep_ms(250);
					emit_beep(80);
					additional_defence = -player_entity->defence;
				}

				if (snowgrave_left <= 0) {
					int hurt = monster_attacks_player(player_entity, monster_entity, additional_defence);
					stats->hurt_counter += hurt;
					if (stats->max_hurted < hurt)
						stats->max_hurted = hurt;
				}
				snowgrave_left--;
				game_state->player->hp = player_entity->hp;

				delta_stamina(game_state->player, 10);
				fight_menu = FIGHT_MENU_MAIN;
				break;
			case FIGHT_MENU_MAGIC:
				if (magic_selected == 0) {
					if (game_state->player->stamina > 25) {
						emit_beep(520);
						sleep_ms(250);
						emit_beep(670);
						sleep_ms(250);
						emit_beep(820);

						delta_hp(game_state->player, rand_range(30, 41));
						player_entity->hp = game_state->player->hp;

						delta_stamina(game_state->player, -25);
						emit_beep(1020);

						if (monster_entity->hp > 0 && snowgrave_left <= 0) {
							int hurt = monster_attacks_player(player_entity, monster_entity, 0);
							stats->hurt_counter += hurt;
							if (stats->max_hurted < hurt)
								stats->max_hurted = hurt;
							game_state->player->hp = player_entity->hp;
							emit_beep(300);
							emit_beep(500);
							emit_beep(300);
						}
						snowgrave_left--;
						fight_menu = FIGHT_MENU_MAIN;
					}
					else {
						emit_beep(120);
					}
				}
				else if (magic_selected == 1) {
					if (game_state->player->stamina > 30) {
						for (int i = 0; i < 4; i++)
						{
							emit_beep(520);
							sleep_ms(50);
							emit_beep(670);
							sleep_ms(50);
							emit_beep(820);
							sleep_ms(50);
							emit_beep(670);
							sleep_ms(50);
						}
						delta_stamina(game_state->player, -30);
						snowgrave_left = 2;
						emit_beep(1520);

						fight_menu = FIGHT_MENU_MAIN;
					}
					else {
						emit_beep(120);
					}
				}
				else if (magic_selected == 2) {
					if (game_state->player->stamina > 49) {
						emit_beep(520);
						sleep_ms(50);
						emit_beep(670);
						sleep_ms(50);
						emit_beep(820);
						sleep_ms(50);
						emit_beep(1070);
						sleep_ms(50);
						
						can_spare = TRUE;
						delta_stamina(game_state->player, -49);

						if (monster_entity->hp > 0 && snowgrave_left <= 0) {
							int hurt = monster_attacks_player(player_entity, monster_entity, 0);
							stats->hurt_counter += hurt;
							if (stats->max_hurted < hurt)
								stats->max_hurted = hurt;
							game_state->player->hp = player_entity->hp;
							emit_beep(300);
							emit_beep(500);
							emit_beep(300);
						}
						snowgrave_left--;
						fight_menu = FIGHT_MENU_MAIN;
					}
					else {
						emit_beep(120);
					}
				}
				break;

			case FIGHT_MENU_SPARE:
				if (spare_selected == 0) {
					if (can_spare) {

						fight_menu = FIGHT_MENU_VICTORY_SPARE;
						running = FALSE;
						result = FIGHT_RESULT_SPARE;
					}
					else {
						emit_beep(120);
					}
				}
				else if (spare_selected == 1) {
					if (game_state->player->stamina >= 35) {
						for (int i = 0; i < 2; i++)
						{
							emit_beep(120);
							sleep_ms(150);
							emit_beep(200);
							sleep_ms(150);
						}
						delta_stamina(game_state->player, -35);
						emit_beep(100);

						fight_menu = FIGHT_MENU_FLEE;
						running = FALSE;
						result = FIGHT_RESULT_FLEE;
					}
					else {
						emit_beep(120);
					}
				}
				break;
			}
		}

		//2. Обработка
		if (need_clear_screen) {
			need_clear_screen = FALSE;
			clear_screen();
		}
		if ((float)monster_entity->hp / (float)monster_entity->max_hp < 0.3) {
			can_spare = TRUE;
		}
		if (game_state->player->hp == 0 || game_state->player->stamina == 0) {
			result = FIGHT_RESULT_DEAD;
			running = FALSE;
			clear_screen();
			printf("\n G A M E  \033[31m♥\033[0m  O V E R");
			break;
			
		}

		//3. Отрисовка
		if (rand_top(100) < 1) {
			fight_menu_label = rand_top(7);
		}

		if (snowgrave_left > 0) printf(COLOR_CYAN);
		printf("\033[H%s\n\n" COLOR_RESET, art);

		switch (fight_menu) {
		case FIGHT_MENU_MAIN:
			if (can_spare) {
				printf("\n                " COLOR_DARK_YELLOW "КТОТАКОПС" COLOR_RESET " безмятежно улыбается!");
				printf("                                                               \n");
				printf("                                                               \n");

			}
			else {
				if (snowgrave_left > 0) {
					printf("\n                КТОТАКОПС замёрзше  улыбается!");
					printf("                                                               \n");
					printf("                                                               \n");
				}
				else {
					switch (fight_menu_label) {
					case 0:
						printf("\n                КТОТАКОПС безумно   улыбается! ");
						break;
					case 1:
						printf("\n                КТОТАКОПС смешно    улыбается! ");
						break;
					case 2:
						printf("\n                КТОТАКОПС задумчиво улыбается! ");
						break;
					case 3:
						printf("\n                КТОТАКОПС глупо     улыбается! ");
						break;
					case 4:
						printf("\n                КТОТАКОПС не только улыбается! ");
						break;
					case 5:
						printf("\n                КТОТАКОПС улыбается улыбается! ");
						break;
					case 6:
						printf("\n                КТОТАКОПС круто     улыбается! ");
						break;
					}
					printf("                                                               \n");
					printf("                                                               \n");
				}
			}
			break;
		case FIGHT_MENU_FIGHT:
			if (can_spare)
				printf("\n              \033[31m♥\033[0m " COLOR_DARK_YELLOW "КТОТАКОПС " COLOR_RESET);
			else
				printf("\n              \033[31m♥\033[0m КТОТАКОПС ");
			for (int i = 1; i <= 10; i++)
			{
				if ((float)(i) / 10.0 <= (float)monster_entity->hp / (float)monster_entity->max_hp)
					printf(COLOR_DARK_GREEN "█");
				else
					printf(COLOR_DARK_RED "█");
			}
			printf(COLOR_RESET " ");
			print_colored_fraction(monster_entity->hp, monster_entity->max_hp);
			printf("                                                \n\n");
			break;

		case FIGHT_MENU_DEFENCE:
			printf("\n              \033[31m♥\033[0m Защищаться и получить +10 ОВ");
			printf("                                                \n\n");
			break;
		case FIGHT_MENU_MAGIC:
			if (magic_selected == 0) {
				printf("\n    \033[31m♥\033[0m Лечащае слово     Снежная могила       Доброе слово         ");
				printf("\n      25 ОВ  Восстанавливает от 30 до 40 здоровья         \n");
			}
			else if (magic_selected == 1) {
				printf("\n      Лечащае слово   \033[31m♥\033[0m Снежная могила       Доброе слово         ");
				printf("\n      30 ОВ  Замораживает противника на 2 хода           \n");
			}
			else if (magic_selected == 2) {
				printf("\n      Лечащае слово     Снежная могила     \033[31m♥\033[0m Доброе слово         ");
				printf("\n      49 ОВ  Противник захочет пощадить вас              \n");
			}
			break;
		case FIGHT_MENU_SPARE:
			if (spare_selected == 0) {
				printf("\n    \033[31m♥\033[0m Пощадить            Сбежать                 ");
				if (can_spare) 
					printf("\n      " COLOR_DARK_YELLOW "КТОТАКОПС" COLOR_RESET " Сдаётся                                     \n");
				else
					printf("\n      КТОТАКОПС имаджинирует как ты щадишь его            \n");
			}
			else if (spare_selected == 1) {
				printf("\n      Пощадить          \033[31m♥\033[0m Сбежать                 ");
				printf("\n      35 ОВ                                                   \n");
			}
			break;
		case FIGHT_MENU_VICTORY:
			;
			int reward_gold = rand_range(20, 50);
			int reward_xp = rand_range(10, 50);
			printf("\n                ПОБЕДА! Получено %d ОП и ", reward_xp);
			print_colored_gold(reward_gold);
			game_state->player->gold += reward_gold;
			player_add_xp(game_state->player, reward_xp);
			sync_entity_with_player(player_entity, game_state->player);

			printf("                                                           \n\n");
			break;
		case FIGHT_MENU_VICTORY_SPARE:
			;
			int reward_gold2 = rand_range(4, 12);
			int reward_xp2 = 0;
			printf("\n                ПОЩАДА! Получено %d ОП и ", reward_xp2);
			print_colored_gold(reward_gold2);
			game_state->player->gold += reward_gold2;
			player_add_xp(game_state->player, reward_xp2);
			sync_entity_with_player(player_entity, game_state->player);

			printf("                                                           \n\n");
			break;
		case FIGHT_MENU_FLEE:
			printf("\n" COLOR_DARK_RED "                Куда бежишь?" COLOR_RESET "                           ");
			printf("\n                                                           \n");
			break;
		default:
			printf("\n	                                                        \n");
			printf("	                                                        \n");
			break;
		}

		
		printf("\n	%s  УР %d   ОЗ ", game_state->player->username, game_state->player->lv);
		for (int i = 1; i <= 10; i++)
		{
			if ((float)(i) / 10.0 <= (float)game_state->player->hp / (float)game_state->player->max_hp)
				printf(COLOR_DARK_YELLOW "█");
			else
				printf(COLOR_DARK_RED "█");
		}
		printf(COLOR_RESET " ");
		print_colored_fraction(game_state->player->hp, game_state->player->max_hp);
		printf("   ОВ ");
		for (int i = 1; i <= 10; i++)
		{
			if ((float)(i) / 10.0 <= (float)game_state->player->stamina / (float)game_state->player->max_stamina)
				printf(COLOR_DARK_BLUE "█");
			else
				printf(COLOR_DARK_RED "█");
		}
		printf(COLOR_RESET " ");
		print_colored_fraction(game_state->player->stamina, game_state->player->max_stamina);
		printf(COLOR_RESET "    \n");
		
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
		
		// 4. TIMING (~30 FPS)
		sleep_ms(33);
	}

	free(art);

	restore_terminal();
	get_confirm();
	init_terminal();
	return result;
}