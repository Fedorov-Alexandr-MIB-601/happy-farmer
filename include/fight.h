#pragma once
#include "structures.h"
#include "entity.h"

typedef enum {
	FIGHT_MENU_MAIN,
	FIGHT_MENU_FIGHT,
	FIGHT_MENU_DEFENCE,
	FIGHT_MENU_MAGIC,
	FIGHT_MENU_SPARE,
	FIGHT_MENU_FIGHT2
} FightMenu;
void start_fight(GameState* game_state, Entity* player_entity, Entity* monster_entity);