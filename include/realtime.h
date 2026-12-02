#pragma once
#include "structures.h"
#include <stdint.h>

//карта и игрок в ней
typedef struct
{
	Player* player;
	int map_height, map_width;
	uint8_t** map; //Короче по 8 байт на тайл можно столько инфы запихать умом
	/*
	* 1 - Наличие стены
	* 2 - Скрипучесть
	* 3 - Коллизия
	* 4 - Триггер
	*/
} RealtimeWorld;

#define MAP_BITMASK_WALL 0
#define MAP_BITMASK_CREAKING 1
#define MAP_BITMASK_COLLISION 2
#define MAP_BITMASK_TRIGGER 3

//Генерирует случайную карту и возвращает указатель на неё
uint8_t** realtime_generate_map(int* out_height, int* out_width);

//Вычищает из памяти
void realtime_free_map(uint8_t** map, int height, int width);

//Возвращает указатель на мир с игроком
RealtimeWorld* realtime_get_world(Player* player, uint8_t generate_up_ladder);

void realtime_free_world(RealtimeWorld* world);

//Пытается сдвинуть игрока, учитывая коллизию. Изменяет world. Если получилось -> TRUE
uint8_t realtime_try_move_player(RealtimeWorld* world, int direction_x, int direction_y);

int main_realtime(void);

void realtime_adventure(GameState* game_state);