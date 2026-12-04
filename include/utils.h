#pragma once
#include "structures.h"
#include "player.h"
#include <stdint.h>
//		----	Функции для помощи при выводе и вводе	----
void clear_screen();
void print_title();
void redraw_to_header();
void get_confirm();

void print_action_selection(char* username);
void print_time_submenu_selection(char* username);
int get_int_input(const char* message);
int get_int_input_range(const char* message, int lowest_value, int highest_value);
void get_string_input(const char* message, char* buffer);
char* get_military_time(int hour);

void remove_newlines(char* str);
void remove_back_spaces(char* str);

int rand_top(int max);
int rand_range(int min, int max);

void print_character_not_exist();

void show_time(GameState* game_state);
void print_id_to_item(GameState* game_state);

void print_colored_number(int value, int max_value);
void print_colored_fraction(int numerator, int denominator);
void print_adventure_hud(GameState* game_state);

void print_light_mode(LightMode light_mode);

void print_colored_gold(int value);

void print_char_tree(int r, int g, int b);
void print_char_rock(int r, int g, int b);


void print_char_tree_col(int brightness);
void print_char_rock_col(int brightness);

void set_bit(uint8_t* source, uint8_t pos, uint8_t value);
uint8_t get_bit(uint8_t* source, uint8_t pos);

int clamp(int value, int min, int max);

void init_terminal(void);
void restore_terminal(void);

char read_key(void);


#if defined(_WIN32)// для windows
#include <windows.h>
#include <conio.h>
#define sleep_ms(ms) Sleep(ms)

static DWORD WINAPI play_sound_async(LPVOID lpParam);

void emit_beep(DWORD freq);

uint64_t get_time_ms(void);
#else // для линупсов
#define _POSIX_C_SOURCE 199309L
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

void sleep_ms(int ms);

void emit_beep(uint32_t freq);

uint64_t get_time_ms(void);
#endif

// Вспомогательная функция для копирования строки в буфер отрисовки
static inline void buf_write(char* buf, int* idx, const char* str) {
	while (*str) {
		buf[(*idx)++] = *str++;
	}
}