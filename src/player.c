#include "player.h"
#include <string.h>

void init_player(Player* player, char* username) {
	strncpy(player->username, username, MAX_TOKEN_LENGTH);
	player->stats = get_empty_stats();
	player->hp = 100;
	player->max_hp = 100;
	player->stamina = 50;
	player->max_stamina = 50;
	player->gold = 0;
	player->lv = 1;
	player->xp = 0;
	player->x = -1;
	player->y = -1;
	for (int i = 0; i < INVENTORY_SIZE; i++)
	{
		player->inventory[i] = 0;
	}
	Lantern lantern;
	lantern.kerosene = 100;
	lantern.max_kerosene = 100;
	lantern.light_mode = LIGHTMODE_NORMAL;
	player->lantern = lantern;
	player->attack = 10;
	player->defence = 10;
}

float get_lightness_multiplier(Lantern* lantern) {
	if (lantern->kerosene <= 0) {
		return 3.0;
	}
	switch (lantern->light_mode) {
	case LIGHTMODE_DISABLED:
		return 3.0;
	case LIGHTMODE_PALE:
		return 1.0;
	case LIGHTMODE_NORMAL:
		return 0.5;
	case LIGHTMODE_BRIGHT:
		return 0.1;
	}

	return 1.0;

}

int get_kerosene_usage(Lantern* lantern) {
	switch (lantern->light_mode) {
	case LIGHTMODE_DISABLED:
		return 0;
	case LIGHTMODE_PALE:
		return 1;
	case LIGHTMODE_NORMAL:
		return 2;
	case LIGHTMODE_BRIGHT:
		return 3;
	}
	return 0;
}

void lantern_decrement_kerosine(Lantern* lantern) {
	lantern->kerosene -= get_kerosene_usage(lantern);
	if (lantern->kerosene < 0) {
		lantern->kerosene = 0;
		lantern->light_mode = LIGHTMODE_DISABLED;
	}
	
}


void delta_hp(Player* player, int value) {
	int tmp = player->hp;
	player->hp += value;
	if (player->hp > player->max_hp)
		player->hp = player->max_hp;
	if (player->hp < 0)
		player->hp = 0;
	int real_delta = player->hp - tmp;
	if (real_delta < 0) {
		player->stats.hurt_counter -= real_delta;
		if (-player->stats.max_hurted < real_delta)
			player->stats.max_hurted = -real_delta;
	}
		


}
void delta_stamina(Player* player, int value) {
	player->stamina += value;
	if (player->stamina > player->max_stamina)
		player->stamina = player->max_stamina;
	if (player->stamina < 0)
		player->stamina = 0;
}


void player_add_xp(Player* player, int value) { 
	player->xp += value;
	while (player->xp >= player->lv * 20) {
		player->xp -= player->lv * 20;
		player_increase_lv(player);
	}
}

void player_increase_lv(Player* player) {
	player->lv++;
	player->attack += 2;
	player->defence += 1;
	player->max_hp += 5;
	player->hp += 5;

	player->max_stamina += 1;
	player->stamina += 1;

}