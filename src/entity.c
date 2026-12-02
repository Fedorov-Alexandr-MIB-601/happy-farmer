#include "entity.h"
#include "constants.h"

Entity entity_factory_get_default(int x, int y) {
	Entity result;
	result.type = EntityNull;

	result.attack = 0;
	result.drop_item_id = -1;
	result.hp = 0;
	result.max_hp = 0;
	result.is_alive = TRUE;
	result.x = x;
	result.y = y;

	return result;
}

Entity entity_factory_get_player(Player* player, int x, int y) {
	Entity result = entity_factory_get_default(x, y);
	result.type = EntityPlayer;

	result.attack = 100;
	result.hp = player->hp;
	result.max_hp = player->max_hp;

	return result;
}

Entity entity_factory_get_rock(int x, int y, int hp) {
	Entity result = entity_factory_get_default(x, y);
	result.type = EntityRock;

	result.hp = 100;
	result.max_hp = 100;
	result.drop_item_id = 2;

	return result;
}

Entity entity_factory_get_healbox(int x, int y) {
	Entity result = entity_factory_get_default(x, y);
	result.type = EntityHealbox;

	result.drop_item_id = -1;

	return result;
}