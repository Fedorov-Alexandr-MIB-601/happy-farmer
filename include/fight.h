#pragma once
#include "structures.h"
#include "entity.h"
#include <stdint.h>

typedef enum {
	FIGHT_MENU_MAIN,
	FIGHT_MENU_FIGHT,
	FIGHT_MENU_DEFENCE,
	FIGHT_MENU_MAGIC,
	FIGHT_MENU_SPARE,
	FIGHT_MENU_VICTORY,
	FIGHT_MENU_VICTORY_SPARE,
	FIGHT_MENU_FLEE



} FightMenu;

typedef enum {
	FIGHT_RESULT_NONE,
	FIGHT_RESULT_FLEE,
	FIGHT_RESULT_SPARE,
	FIGHT_RESULT_VICTORY,
	FIGHT_RESULT_DEAD

} FightResult;
FightResult start_fight(GameState* game_state, Entity* player_entity, Entity* monster_entity);