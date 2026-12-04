#pragma once
#include "player.h"
#include <stdint.h>
typedef enum {
	EntityNull,
	EntityPlayer,
	EntityRock,
	EntityTree,
	EntityMonster,

	EntityNullTrigger = 128, //Восьмой бит значит триггер
	EntityHealbox,
	EntityLadderUp,
	EntityLadderDown

} EntityType;

typedef struct {

	EntityType type;

	int x, y; // Координаты на карте

	int hp, max_hp; // Прочность ресурса или здоровье зверя

	int attack; // Урон (0 для мирных ресурсов)
	int defence;

	int drop_item_id; // Какой ID предмета из items.txt упадёт в рюкзак

	int is_alive; // 1 -- объект на карте, 0 -- уничтожен/собран

} Entity;

uint8_t is_trigger(EntityType type);

Entity entity_factory_get_default(EntityType type, int x, int y);
Entity entity_factory_get_player(Player* player, int x, int y);
Entity entity_factory_get_monster(int x, int y, int hp, int max_hp, int attack, int defence);
Entity entity_factory_get_rock(int x, int y, int hp);
Entity entity_factory_get_tree(int x, int y, int hp);

void EA_attacks_EB(Entity* A, Entity* B);
void EA_attacks_EB_add(Entity* A, Entity* B, int A_addittional_attack, int B_additional_defence);
void player_attacks_monster(Entity* player, Entity* monster, int additional_attack);
void monster_attacks_player(Entity* player, Entity* monster, int adittional_defence);

void sync_entity_with_player(Entity* player_entity, Player* player);