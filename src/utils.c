#include "utils.h"

#include "constants.h"
#include "structures.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>



#ifdef _WIN32
#include <Windows.h>
#endif

void clear_screen() {
	printf("\033[2J\033[H");
	fflush(stdout);
	return;
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

void print_title() {
	printf("|-------------------------------|\n");
	printf("| H A P P Y   F A R M E R v0.04 |\n");
	printf("|-------------------------------|\n\n");
}

void redraw_to_header() {
	clear_screen();
	print_title();
}

void get_confirm() {
	printf("\nОжидание подтверждения...");
	getchar();
}

void print_action_selection(char* username)
{

	printf("Что ты выберешь, %s?\n", username);
	printf("[0]  - Выход\n");
	printf("[1]  - Создать персонажа\n");
	printf("[2]  - Карточка персонажа\n");
	printf("[3]  - Управление временем\n");
	printf("[4]  - Посмотреть инвентарь\n");
	printf("[5]  - Положить предмет в слот\n");
	printf("[6]  - Выбросить предмет\n");
	printf("[7]  - Поиск предмета в рюкзаке по названию\n");
	printf("[8]  - Записать состояние в дневник фермера\n");
	printf("[9]  - Парсер файла настроек\n");
	printf("[10] - Отправиться в приключение\n");
	printf("[11] - Пойти в магазин\n");
	printf("[12] - Приключение 30FPS");

}

void print_time_submenu_selection(char* username) {
	printf("Что ты выберешь, %s?\n", username);
	printf("[0] - Назад\n");
	printf("[1] - Посмотреть на часы\n");
	printf("[2] - Ждать\n");
	printf("[3] - Лечь спать\n");

}


#include <errno.h>
#include <limits.h>
#include <ctype.h>
int get_int_input2(int* out) {
	char line[128];
	char* end;

	if (fgets(line, sizeof line, stdin) == NULL) {
		return 1;
	}
	if (line[0] == '\n') {
		return 3;
	}

	errno = 0;
	long value = strtol(line, &end, 10);

	while (isspace((unsigned char)*end)) end++;

	if (end == line || *end != '\0' || errno == ERANGE ||
		value < INT_MIN || value > INT_MAX) {
		//puts("Введите одно целое число");
		return 2;
	}
	*out = (int)value;
	return 0;
}

int get_int_input(const char* message)
{
	
	while (1)
	{
		printf(message);
		printf("\n>>>");

		int result = -1;
		int exit_code = get_int_input2(&result);
		if (exit_code != 0) {
			printf("Кажется, это не число...\n");
			continue;
		}
		return result;
	}
	return -1;
}

int get_int_input_range(const char* message, int lowest_value, int highest_value)
{
	while (1)
	{
		int input = get_int_input(message);

		if (input < lowest_value || input > highest_value) {
			printf("Число дожно быть в диапазоне от %d до %d включительно!\n", lowest_value, highest_value);
			continue;
		}
		return input;
	}
	return -1;
}


void get_string_input(const char* message, char* destination_buffer) {
	if (destination_buffer == NULL) return;


	printf("%s\n>>> ", message);
	//Опять что-ли себе на комп линукс поставить???
#ifdef _WIN32
	// На Windows читаем в UTF-16, чтобы консоль не ломала кириллицу
	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
	wchar_t wbuffer[512];
	DWORD charsRead = 0;

	// Читаем из консоли Windows
	if (ReadConsoleW(hStdin, wbuffer, sizeof(wbuffer) / sizeof(wchar_t) - 1, &charsRead, NULL)) {
		wbuffer[charsRead] = L'\0';

		// Конвертируем прочитанную широкую строку (UTF-16) в UTF-8
		WideCharToMultiByte(CP_UTF8, 0, wbuffer, -1, destination_buffer, MAX_TOKEN_LENGTH, NULL, NULL);
	}
	else {
		// Запасной вариант (если ввод был перенаправлен из файла, а не из реальной консоли)
		if (fgets(destination_buffer, MAX_TOKEN_LENGTH, stdin) == NULL) {
			destination_buffer[0] = '\0';
		}
	}
#else
	// На Linux / macOS fgets работает с UTF-8 идеально
	if (fgets(destination_buffer, MAX_TOKEN_LENGTH, stdin) == NULL) {
		destination_buffer[0] = '\0';
	}
#endif

	// Убираем \r и \n на конце
	remove_newlines(destination_buffer);
}

char* get_military_time(int hour)
{
	static char result[sizeof("00:00")];

	hour = (hour % 24 + 24) % 24;

	snprintf(result, sizeof result, "%02d:00", hour);

	return result;
}

void remove_newlines(char* str) {
	if (str == NULL)
		return;

	int original = 0;
	int edited = 0;

	while (str[original] != '\0') {
		if (str[original] != '\n' && str[original] != '\r') {
			str[edited] = str[original];
			edited++;
		}
		original++;
	}
	str[edited] = '\0';
}

//Смешной каламбур
void remove_back_spaces(char* str) {
	if (str == NULL)
		return;

	int i = strlen(str) - 1;

	while (str[i] == ' ') {
		str[i] = '\0';
		i--;
		if (i < 0) {
			break;
		}
	}
}


int rand_top(int max) {
	if (max == 0) return 0;
	return rand() % max;
}

int rand_range(int min, int max) {
	return (rand_top(max - min)) + min;
}

void print_character_not_exist() {
	redraw_to_header();
	printf("\033[31mПерсонаж не создан!\033[0m\n");
	printf("Пожалуйста, создайте персонажа чтобы продолжить!\n");
}


void show_time(GameState* game_state) {
	printf("День %d, %s", game_state->current_day, get_military_time(game_state->current_hour));
}
void print_id_to_item(GameState* game_state) {
	for (int i = 1; i < MAX_ITEMS_COUNT; i++)
	{
		printf("[%d] - %s\n", i, game_state->item_id_to_name[i]);
	}

}

void print_colored_number(int value, int max_value) {
	int promile = 1000 * value / max_value;
	if (promile < 333) {
		printf("\033[31m%d\033[0m", value);
	}
	else if (promile < 666) {
		printf("\033[33m%d\033[0m", value);
	}
	else {
		printf("\033[32m%d\033[0m", value);
	}
}

void print_colored_fraction(int numerator, int denominator) {
	print_colored_number(numerator, denominator);
	printf("/%d", denominator);
}

void print_adventure_hud(GameState* game_state) {
	printf("HP: ");
	print_colored_fraction(game_state->player->hp, game_state->player->max_hp);
	printf(" | Выносливость: ");
	print_colored_fraction(game_state->player->stamina, game_state->player->max_stamina);
	printf(" | Золото: \033[33m%dG\033[0m", game_state->player->gold);
	printf(" | Этаж: \033[36m%d\033[0m", game_state->adventure_depth);
	printf(" | Время: %s     ", get_military_time(game_state->current_hour));
	printf("\n\n");
	printf("Фонарь: ");
	print_light_mode(game_state->player->lantern.light_mode);
	int yellowness = 255 - 64 * game_state->player->lantern.light_mode;
	printf(" | Расход: \033[38;2;255;255;%dm%d\033[0m", yellowness, game_state->player->lantern.light_mode);
	printf(" | Керосин: ");
	print_colored_fraction(game_state->player->lantern.kerosene, game_state->player->lantern.max_kerosene);
	printf("     ");
}

void print_light_mode(LightMode light_mode) {
	switch (light_mode) {
	case LIGHTMODE_DISABLED:
		printf("ВЫКЛЮЧЕН");
		break;
	case LIGHTMODE_PALE:
		printf("ТУСКЛЫЙ");
		break;
	case LIGHTMODE_NORMAL:
		printf("ОБЫЧНЫЙ");
		break;
	case LIGHTMODE_BRIGHT:
		printf("ЯРКИЙ");
		break;
	}
}

void print_colored_gold(int value) {
	printf("\033[33m%dG\033[0m", value);
}

void print_char_tree(int r, int g, int b) {
	printf("\033[38;2;%d;%d;%dm▲\033[0m", r, g, b);
}

void print_char_rock(int r, int g, int b) {
	printf("\033[38;2;%d;%d;%dm■\033[0m", r, g, b);
}


void print_char_tree_col(int brightness) {
	print_char_tree(0, 255 * ((float)(brightness) / 255.0), 0);
}
void print_char_rock_col(int brightness) {
	print_char_rock(0, 255 * ((float)(brightness) / 255.0), 255 * ((float)(brightness) / 255.0));
}


void set_bit(uint8_t* source, uint8_t pos, uint8_t value) {
	pos %= 8;
	if (value)
		*source |= (1u << pos);
	else
		*source &= ~(1u << pos);
}

uint8_t get_bit(uint8_t* source, uint8_t pos) {
	if (*source & (1u << pos))
		return TRUE;
	else
		return FALSE;
}

int clamp(int value, int min, int max) {
	if (value < min) return min;
	if (value > max) return max;
	return value;
}