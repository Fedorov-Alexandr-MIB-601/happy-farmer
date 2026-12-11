#pragma once
#include "structures.h"
#include <stdint.h>
#include "player.h"
#include "entity.h"
#include <time.h>

//карта и игрок в ней
typedef struct
{
	Player* player;
	int map_height, map_width;
	/*
	* 1 - Наличие стены
	* 2 - Скрипучесть
	* 3 - Коллизия
	* 4 - Триггер
	* 5 - Скрипучесть revealed
	*/
	uint8_t** map; //Короче по 8 байт на тайл можно столько инфы запихать умом
	
	Entity* entities; //Массив сущностей
	int entities_count, max_entities_count;
	int entity_player_index;
	time_t start_time;
} RealtimeWorld;



void init_adventure_result(AdventureResult* adv_result);

#define MAP_BITMASK_WALL 0
#define MAP_BITMASK_CREAKING 1
#define MAP_BITMASK_COLLISION 2
#define MAP_BITMASK_TRIGGER 3
#define MAP_BITMASK_CREAKING_REVEALED 4

//Генерирует случайную карту и возвращает указатель на неё
uint8_t** realtime_generate_map(int* out_height, int* out_width);

//Вычищает из памяти
void realtime_free_map(uint8_t** map, int height, int width);

//Возвращает указатель на мир с игроком
RealtimeWorld* realtime_get_world(GameState* game_state, uint8_t generate_up_ladder);


void realtime_free_world(RealtimeWorld* world);

//Пытается сдвинуть сущность, учитывая коллизию. Изменяет world. Если получилось -> TRUE
uint8_t try_move_entity(RealtimeWorld* world, Entity* entity, int direction_x, int direction_y);


void realtime_adventure(GameState* game_state);

//Возвращает индекс заспавненной сущности
int spawn_entity(RealtimeWorld* world, Entity entity);

Entity* find_entity_by_pos(RealtimeWorld* world, int x, int y);

uint8_t try_process_trigger(GameState* game_state, RealtimeWorld** world, int x, int y);
Entity* find_entity_trigger_by_pos(RealtimeWorld* world, int x, int y);


uint8_t realtime_get_first_empty_cell(RealtimeWorld* world, int* out_x, int* out_y);
uint8_t realtime_get_random_empty_cell(RealtimeWorld* world, int* out_x, int* out_y);


uint8_t realtime_is_cell_collision_empty(RealtimeWorld* world, int x, int y);
uint8_t realtime_is_cell_trigger_empty(RealtimeWorld* world, int x, int y);
uint8_t realtime_is_cell_empty(RealtimeWorld* world, int x, int y);
uint8_t realtime_is_cell_creaking(RealtimeWorld* world, int x, int y);

void realtime_next_floor(GameState* game_state, RealtimeWorld** pworld, uint8_t generate_up_ladder);




void realtime_adventure_diary(GameState* game_state, AdventureResult* adv_result);