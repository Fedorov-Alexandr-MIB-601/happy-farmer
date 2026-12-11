#include "serializer.h"
#include <stdio.h>
#include <stdlib.h>

int serialize(const char* savefile_name, GameState* game_state) {
    SaveStructure save_structure;
    save_structure.current_day = game_state->current_day;
    save_structure.current_hour = game_state->current_hour;
    save_structure.player = *(game_state->player);
    

    FILE* fp = fopen(savefile_name, "wb");
    if (!fp) return 0;
    size_t written = fwrite(&save_structure, sizeof(SaveStructure), 1, fp);
    fclose(fp);
    return (written == 1);
}

int deserialize(const char* savefile_name, GameState* out_game_state) {
    SaveStructure save_structure;

    FILE* fp = fopen(savefile_name, "rb");
    if (!fp) return 0;
    size_t read_count = fread(&save_structure, sizeof(SaveStructure), 1, fp);
    fclose(fp);
    if (read_count == 0) return FALSE;

    
    out_game_state->current_day = save_structure.current_day;
    out_game_state->current_hour = save_structure.current_hour;
    Player* player = malloc(sizeof(Player));
    *player = save_structure.player;
    out_game_state->player = player;
    return TRUE;
}