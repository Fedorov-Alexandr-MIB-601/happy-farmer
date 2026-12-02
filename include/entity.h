#pragma once


typedef enum {
	EntityPlayer
} EntityType;

typedef struct {

	EntityType type;

	int x, y; // Координаты на карте

	int hp, max_hp; // Прочность ресурса или здоровье зверя

	int attack; // Урон (0 для мирных ресурсов)

	int drop_item_id; // Какой ID предмета из items.txt упадёт в рюкзак

	int is_alive; // 1 -- объект на карте, 0 -- уничтожен/собран

} Entity;

Entity entity_factory_get_player(int x, int y);