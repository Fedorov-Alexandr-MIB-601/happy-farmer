#pragma once
#include "structures.h"

typedef struct {
	int current_day;
	int current_hour;
	Player player;
} SaveStructure;


int serialize(const char* savefile_name, GameState* game_state);

int deserialize(const char* savefile_name, GameState* out_game_state);