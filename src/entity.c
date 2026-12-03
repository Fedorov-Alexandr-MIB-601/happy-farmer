#include "entity.h"
#include "constants.h"

Entity entity_factory_get_default(EntityType type, int x, int y) {
	Entity result;
	result.type = type;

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
	Entity result = entity_factory_get_default(EntityPlayer, x, y);

	result.attack = 100;
	result.hp = player->hp;
	result.max_hp = player->max_hp;

	return result;
}

Entity entity_factory_get_rock(int x, int y, int hp) {
	Entity result = entity_factory_get_default(EntityRock, x, y);

	result.hp = hp;
	result.max_hp = hp;
	result.drop_item_id = 2;

	return result;
}

Entity entity_factory_get_tree(int x, int y, int hp) {
	Entity result = entity_factory_get_default(EntityTree, x, y);

	result.hp = hp;
	result.max_hp = hp;
	result.drop_item_id = 1;

	return result;
}


uint8_t is_trigger(EntityType type) {
	if (type & (1u << 7))
		return TRUE;
	else
		return FALSE;

}

