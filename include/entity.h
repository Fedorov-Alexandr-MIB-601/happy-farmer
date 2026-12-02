#pragma once
#include "player.h"

typedef enum {
	EntityNull,
	EntityPlayer,
	EntityRock,
	EntityTree,
	EntityHealbox

} EntityType;

typedef struct {

	EntityType type;

	int x, y; // Координаты на карте

	int hp, max_hp; // Прочность ресурса или здоровье зверя

	int attack; // Урон (0 для мирных ресурсов)

	int drop_item_id; // Какой ID предмета из items.txt упадёт в рюкзак

	int is_alive; // 1 -- объект на карте, 0 -- уничтожен/собран

} Entity;

Entity entity_factory_get_default(int x, int y);
Entity entity_factory_get_player(Player* player, int x, int y);
Entity entity_factory_get_rock(int x, int y, int hp);

Entity entity_factory_get_healbox(int x, int y);

