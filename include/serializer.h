#pragma once
#include "structures.h"
#include <time.h>

typedef struct {
	int current_day;
	int current_hour;
	Player player;
	time_t timestamp;
} SaveStructure;



int deserialize_raw(const char* savefile_name, SaveStructure* out_save_structure);

int serialize(const char* savefile_name, GameState* game_state);

int deserialize(const char* savefile_name, GameState* out_game_state);