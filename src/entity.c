#include "entity.h"
#include "constants.h"

Entity entity_factory_get_player(int x, int y) {
	Entity result;

	result.type = EntityPlayer;

	result.attack = 1;
	result.drop_item_id = -1;
	result.hp = 100;
	result.max_hp = 100;
	result.is_alive = TRUE;
	result.x = x;
	result.y = y;

	return result;
}