#pragma once
#include "constants.h"
#include "stats.h"

typedef enum {
    LIGHTMODE_DISABLED,
    LIGHTMODE_PALE,
    LIGHTMODE_NORMAL,
    LIGHTMODE_BRIGHT
} LightMode;


typedef struct {
    int kerosene;
    int max_kerosene;
    LightMode light_mode;
} Lantern;

typedef struct {
    char username[MAX_TOKEN_LENGTH];
    Stats stats;
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int x, y; // Не используется. (оставлено для обратной совместимости)
    int inventory[INVENTORY_SIZE];
    Lantern lantern;
    int attack;
    int defence;
    int lv, xp;
} Player;



float get_lightness_multiplier(Lantern* lantern);

int get_kerosene_usage(Lantern* lantern);
void lantern_decrement_kerosine(Lantern* lantern);

void init_player(Player* player, char* username);

void delta_hp(Player* player, int value);
void delta_stamina(Player* player, int value);

void player_add_xp(Player* player, int value); //ОТСЫЛКА НА AD_XP !???

void player_increase_lv(Player* player); 