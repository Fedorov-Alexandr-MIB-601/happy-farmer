#include "serializer.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int serialize(const char* savefile_name, GameState* game_state) {
    SaveStructure save_structure;
    save_structure.current_day = game_state->current_day;
    save_structure.current_hour = game_state->current_hour;
    save_structure.player = *(game_state->player);
    save_structure.timestamp = time(NULL);

    FILE* fp = fopen(savefile_name, "wb");
    if (!fp) return 0;
    size_t written = fwrite(&save_structure, sizeof(SaveStructure), 1, fp);
    fclose(fp);
    return (written == 1);
}

int deserialize(const char* savefile_name, GameState* out_game_state) {
    SaveStructure save_structure;
    if (!deserialize_raw(savefile_name, &save_structure)) return FALSE;
    out_game_state->current_day = save_structure.current_day;
    out_game_state->current_hour = save_structure.current_hour;
    if (out_game_state->player == NULL) {
        Player* player = malloc(sizeof(Player));
        out_game_state->player = player;
    }
    
    *(out_game_state->player) = save_structure.player;
    out_game_state->last_time_loaded = time(NULL);
    return TRUE;
}

int deserialize_raw(const char* savefile_name, SaveStructure* out_save_structure) {

    FILE* fp = fopen(savefile_name, "rb");
    if (!fp) return FALSE;
    size_t read_count = fread(out_save_structure, sizeof(SaveStructure), 1, fp);
    fclose(fp);
    if (read_count == 0) return FALSE;
    return TRUE;
}