#include "entity.h"
#include "constants.h"
#include "utils.h"

Entity entity_factory_get_default(EntityType type, int x, int y) {
	Entity result;
	result.type = type;

	result.attack = 0;
	result.defence = 0;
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

	result.attack = player->attack;
	result.defence = player->defence;
	result.hp = player->hp;
	result.max_hp = player->max_hp;

	return result;
}

Entity entity_factory_get_monster(int x, int y, int hp, int max_hp, int attack, int defence) {
	Entity result = entity_factory_get_default(EntityMonster, x, y);

	result.attack = attack;
	result.defence = defence;
	result.hp = hp;
	result.max_hp = max_hp;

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

void EA_attacks_EB(Entity* A, Entity* B) {
	int damage = A->attack - (B->defence / 2);
	if (damage <= 0) damage = 1;
	B->hp -= damage;

	B->hp = clamp(B->hp, 0, B->max_hp);
}

void EA_attacks_EB_add(Entity* A, Entity* B, int A_addittional_attack, int B_additional_defence) {
	int damage = (A->attack + A_addittional_attack) - ((B->defence + B_additional_defence) / 2);
	if (damage <= 0) damage = 1;
	B->hp -= damage;

	B->hp = clamp(B->hp, 0, B->max_hp);
}

//Возвращает нанесённый урон
int player_attacks_monster(Entity* player, Entity* monster, int additional_attack) {
	int damage = player->attack + additional_attack - (monster->defence / 2);
	if (damage <= 0) damage = 1;
	monster->hp -= damage;

	monster->hp = clamp(monster->hp, 0, monster->max_hp);
	return damage;
}
//Возвращает полученный урон
int monster_attacks_player(Entity* player, Entity* monster, int adittional_defence) {
	int damage = monster->attack - ((adittional_defence + player->defence) / 2);
	if (damage <= 0) damage = 1;
	player->hp -= damage;

	player->hp = clamp(player->hp, 0, player->max_hp);
	return damage;
}

void sync_entity_with_player(Entity* player_entity, Player* player) {
	player_entity->attack = player->attack;
	player_entity->defence = player->defence;
	player_entity->hp = player->hp;
	player_entity->max_hp = player->max_hp;
}