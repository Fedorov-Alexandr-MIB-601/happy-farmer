#pragma once

#include "constants.h"
#include "player.h"
#include "map.h"
#include <stdint.h>
#include <time.h>
//		----	Структуры	----



typedef struct {
	int level_depth;
	int rocks_mined;
	int trees_mined;
	int healbox_taken;
	int monsters_killed;
	int monsters_spared;

	uint8_t is_farmer_gospitalized;
} AdventureResult;

typedef struct {
	int current_day;
	int current_hour;
	Player* player;
	World* world;
	int adventure_depth;
	char item_id_to_name[MAX_ITEMS_COUNT][MAX_TOKEN_LENGTH];
	AdventureResult advenure_result;

	time_t last_time_loaded;

} GameState;