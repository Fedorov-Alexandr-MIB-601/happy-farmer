#include "realtime.h"

#include <math.h>
#include "constants.h"
#include <stdio.h>
#include <stdlib.h>
#include "entity.h"
#include <string.h>
#include "menu.h"
#include "fight.h"

#include <time.h>





#define SPECIAL_MESSAGE_BUFFER_SIZE 1024


#include "utils.h"
#include "player.h"

void realtime_adventure(GameState* game_state) {
    init_terminal();

    AdventureResult* adv_result = &game_state->advenure_result; //Сократитель ссылок
    init_adventure_result(adv_result);

    game_state->adventure_depth = 1;

    Player* player = game_state->player;

    RealtimeWorld* world = realtime_get_world(game_state, TRUE);
    


    // Буфер увеличен до 32768 байт для хранения невидимых ANSI escape-байт
    char* buffer = malloc(32768 * sizeof(char));

    int special_buffer_index = 0;
    
    char special_message_buffer[SPECIAL_MESSAGE_BUFFER_SIZE]= {' '};
    
    uint8_t running = TRUE;
    while (running) {
        uint64_t now = get_time_ms();
        

        // 1. INPUT
        char key = read_key();
        if (key == 'r' || key == 'R') clear_screen();
        if (key == 'q' || key == 'Q') {
            Entity* exit = find_entity_trigger_by_pos(world, world->entities[world->entity_player_index].x, world->entities[world->entity_player_index].y);
            if (exit != NULL) {
                if (exit->type == EntityLadderUp)
                    running = FALSE;
            }

            time_t end_time = time(NULL);
            double speedrun_time = difftime(end_time, world->start_time);
            if (speedrun_time < player->stats.level_speedrun_record_seconds || game_state->player->stats.level_speedrun_record_seconds < 0) {
                player->stats.level_speedrun_record_seconds = speedrun_time;
            }
        }
        if (key == 'l' || key == 'L') {
            restore_terminal();
            // Начало  обычного терминала
            lantern_mode_menu(game_state);
            // Конец обычного терминала
            init_terminal();

        }

        int x_dir = 0;
        int y_dir = 0;
        if (key == 'w' || key == 'W') { 
            x_dir = 0;
            y_dir = -1;
            special_buffer_index = 0;
            for (int i = 0; i < SPECIAL_MESSAGE_BUFFER_SIZE - 1; i++)
                special_message_buffer[i] = ' ';
            special_message_buffer[SPECIAL_MESSAGE_BUFFER_SIZE - 1] = '\0';
        }
        if (key == 'a' || key == 'A') {
            x_dir = -1;
            y_dir = 0;
            special_buffer_index = 0;
            for (int i = 0; i < SPECIAL_MESSAGE_BUFFER_SIZE - 1; i++)
                special_message_buffer[i] = ' ';
            special_message_buffer[SPECIAL_MESSAGE_BUFFER_SIZE - 1] = '\0';
        }
        if (key == 's' || key == 'S') {
            x_dir = 0;
            y_dir = 1;
            special_buffer_index = 0;
            for (int i = 0; i < SPECIAL_MESSAGE_BUFFER_SIZE - 1; i++)
                special_message_buffer[i] = ' ';
            special_message_buffer[SPECIAL_MESSAGE_BUFFER_SIZE - 1] = '\0';
        }
        if (key == 'd' || key == 'D') {
            x_dir = 1;
            y_dir = 0;
            special_buffer_index = 0;
            for (int i = 0; i < SPECIAL_MESSAGE_BUFFER_SIZE - 1; i++)
                special_message_buffer[i] = ' ';
            special_message_buffer[SPECIAL_MESSAGE_BUFFER_SIZE - 1] = '\0';
        }

        // 2. UPDATE
        int m_dir_x[4] = { 0, 0, -1, 1 };
        int m_dir_y[4] = { -1, 1, 0, 0 };
        for (int i = 0; i < world->entities_count; i++)
        {
            if (world->entities[i].type == EntityMonster) {
                
                if (rand_top(1000) < 50) {
                    int dir = rand_top(4);
                    try_move_entity(world, &world->entities[i], m_dir_x[dir], m_dir_y[dir]);
                }
                
            }
        }

        int* p_player_pos_x = &world->entities[world->entity_player_index].x;
        int* p_player_pos_y = &world->entities[world->entity_player_index].y;

        if (try_move_entity(world, &world->entities[world->entity_player_index], x_dir, y_dir)) {
            player->stats.steps_counter++;
            delta_stamina(player, -1);
            world->entities[world->entity_player_index].hp = player->hp;

            lantern_decrement_kerosine(&(player->lantern));

            int old_healbox_count = adv_result->healbox_taken;
            try_process_trigger(game_state, &world, *p_player_pos_x, *p_player_pos_y);
            int new_healbox_count = adv_result->healbox_taken;

            if (new_healbox_count > old_healbox_count) {
                buf_write(special_message_buffer, &special_buffer_index, COLOR_GREEN "АПТЕЧКА (ТМ)" COLOR_RESET " - Одно прикосновение, и здоровье снова в" 
                    COLOR_DARK_RED " сердце " COLOR_RESET "вашем содержится!\n");
            }

            p_player_pos_x = &world->entities[world->entity_player_index].x; //Ссылка на world может быть устаревшей
            p_player_pos_y = &world->entities[world->entity_player_index].y;

            //Потухшй фонарь
            if (player->lantern.light_mode == LIGHTMODE_DISABLED) {
                if (rand_range(0, 100) < 20) {
                    delta_hp(player, -5);
                    world->entities[world->entity_player_index].hp = player->hp;

                    delta_stamina(player, -2);
                    buf_write(special_message_buffer, &special_buffer_index, COLOR_RED "ПОД НОГИ СМОТРИ! " COLOR_RESET);
                }
            }

            //Хрупкий пол
            if (realtime_is_cell_creaking(world, *p_player_pos_x, *p_player_pos_y)) {
                if (get_bit(&world->map[*p_player_pos_y][*p_player_pos_x], MAP_BITMASK_CREAKING_REVEALED)) {
                    if (rand_top(100) < 50) {
                        realtime_next_floor(game_state, &world, FALSE);
                        delta_stamina(player, -5);

                        delta_hp(player, -15);
                        world->entities[world->entity_player_index].hp = player->hp;

                        buf_write(special_message_buffer, &special_buffer_index, COLOR_RED "ТЫ ПРОВАЛИЛСЯ! " COLOR_RESET);
                        emit_beep(880);
                    }
                    else {
                        int index = 0;
                        buf_write(special_message_buffer, &special_buffer_index, COLOR_RED "ПОЛ СКРИПИТ! " COLOR_RESET);
                    }

                }
                else {
                    set_bit(&world->map[*p_player_pos_y][*p_player_pos_x], MAP_BITMASK_CREAKING_REVEALED, TRUE);
                    
                    buf_write(special_message_buffer, &special_buffer_index, COLOR_RED "ОСТОРОЖНО! СКРИПУЧИЙ ПОЛ! " COLOR_RESET);
                    

                }
            } 
        } //try_move
        else {
            if (x_dir != 0 || y_dir != 0) {
                Entity* entity = find_entity_by_pos(world, world->entities[world->entity_player_index].x + x_dir,
                    world->entities[world->entity_player_index].y + y_dir);
                if (entity != NULL) {
                    if (entity->type != EntityMonster) {
                        uint8_t critical_hit = rand_top(100) < 10;
                        int damage = entity->hp;
                        if (critical_hit)
                            EA_attacks_EB_add(&world->entities[world->entity_player_index], entity, 
                                world->entities[world->entity_player_index].attack, 0);
                        else
                            EA_attacks_EB_add(&world->entities[world->entity_player_index], entity, 0, 0);
                        damage -= entity->hp;
                        delta_stamina(player, -2);
                        char damage_text[32] = {'\0'};
                        char hp_left_text[32] = { '\0' };
                        snprintf(damage_text, sizeof(damage_text), "%d", damage);
                        snprintf(hp_left_text, sizeof(hp_left_text), "%d", entity->hp);

                        if (critical_hit)
                            buf_write(special_message_buffer, &special_buffer_index, "Критический удар: ");
                        else
                            buf_write(special_message_buffer, &special_buffer_index, "Нанёс урона: ");
                        buf_write(special_message_buffer, &special_buffer_index, damage_text);
                        buf_write(special_message_buffer, &special_buffer_index, "                 \nОсталось прочности: ");
                        buf_write(special_message_buffer, &special_buffer_index, hp_left_text);

                        if (entity->hp == 0) {
                            if (entity->type == EntityRock) {
                                adv_result->rocks_mined++;
                                player->stats.rocks_mined++;
                            }
                            else if (entity->type == EntityTree) {
                                adv_result->trees_mined++;
                                player->stats.trees_mined++;

                            }
                            entity->is_alive = FALSE;
                            set_bit(&world->map[entity->y][entity->x], MAP_BITMASK_COLLISION, FALSE);
                            entity->x = -1;
                            entity->y = -1;
                            if (add_item(player, entity->drop_item_id)) {
                                buf_write(special_message_buffer, &special_buffer_index, COLOR_GREEN "                     \nПолучен предмет " COLOR_RESET);
                                buf_write(special_message_buffer, &special_buffer_index, game_state->item_id_to_name[entity->drop_item_id]);
                                buf_write(special_message_buffer, &special_buffer_index, COLOR_GREEN "! " COLOR_RESET);
                            }
                            else {
                                buf_write(special_message_buffer, &special_buffer_index, COLOR_RED "                     \nВ инвентаре нет места! " COLOR_RESET);
                            }

                        }
                    }
                    else { //Monster
                        FightResult fight_result = start_fight(game_state, &world->entities[world->entity_player_index], entity);
                        switch (fight_result) {
                        case FIGHT_RESULT_VICTORY:
                            adv_result->monsters_killed++;
                            player->stats.monsters_killed++;

                            entity->is_alive = FALSE;
                            set_bit(&world->map[entity->y][entity->x], MAP_BITMASK_COLLISION, FALSE);
                            entity->x = -1;
                            entity->y = -1;
                            buf_write(special_message_buffer, &special_buffer_index, COLOR_DARK_RED "МОНСТР УБИТ " COLOR_RESET);
                            if (add_item(player, entity->drop_item_id)) {
                                buf_write(special_message_buffer, &special_buffer_index, COLOR_GREEN "Получен предмет " COLOR_RESET);
                                buf_write(special_message_buffer, &special_buffer_index, game_state->item_id_to_name[entity->drop_item_id]);
                                buf_write(special_message_buffer, &special_buffer_index, COLOR_GREEN "! " COLOR_RESET);
                            }
                            break;
                        case FIGHT_RESULT_SPARE:
                            adv_result->monsters_spared++;
                            player->stats.monsters_spared++;
                            entity->is_alive = FALSE;
                            set_bit(&world->map[entity->y][entity->x], MAP_BITMASK_COLLISION, FALSE);
                            entity->x = -1;
                            entity->y = -1;
                            buf_write(special_message_buffer, &special_buffer_index, COLOR_DARK_GREEN "Ты пощадил монстра" COLOR_RESET);
                            break;
                        case FIGHT_RESULT_FLEE:
                            buf_write(special_message_buffer, &special_buffer_index, COLOR_DARK_YELLOW "Ты убежал" COLOR_RESET);
                            break;
                        case FIGHT_RESULT_DEAD:
                            
                            clear_screen();
                            break;
                        }
                    }

                }
            }
        }
        
        if (game_state->current_hour == 2 || player->hp == 0 || player->stamina == 0) {
            running = FALSE;
            redraw_to_header();
            printf("Злобные спасательные корпорации и большая фарма\nукрали у тебя ");
            print_colored_gold(player->gold / 2);
            printf(" пока ты был в отключке :(\n");
            player->gold /= 2;
            printf("Кроме того, компания" COLOR_GREEN " АПТЕЧКА (ТМ)" COLOR_RESET " взыскала с тебя ");
            print_colored_gold(10 * adv_result->healbox_taken);
            printf(" за использованные тобой " COLOR_GREEN "АПТЕЧКИ (ТМ)" COLOR_RESET "\n\n");
            player->gold -= 10 * adv_result->healbox_taken;
            player->stats.death_counter++;
            break;
        }
        // 3. RENDER

        
        int idx = 0;

        for (int y = 0; y < world->map_height; y++) {
            for (int x = 0; x < world->map_width; x++) {

                uint8_t entity_was_drawn = FALSE;
                
                //Бледный фонарь был бесполезный, поэтому вот вариант с бетментом
                int dist_x = x - world->entities[world->entity_player_index].x;
                int dist_y = y - world->entities[world->entity_player_index].y;
                dist_y *= 2; //Коррекция соотношения сторон (примерно)
                float threshold = 0;
                switch (game_state->player->lantern.light_mode) {
                case LIGHTMODE_DISABLED:
                    threshold = 4;
                    break;
                case LIGHTMODE_PALE:
                    threshold = 8;
                    break;
                case LIGHTMODE_NORMAL:
                    threshold = 15;
                    break;
                case LIGHTMODE_BRIGHT:
                    threshold = 31;
                    break;
                }
                if (sqrt(dist_x * dist_x + dist_y * dist_y) > threshold) {
                    buffer[idx++] = ' ';
                    continue;
                }

                
                for (int i = 0; i < world->entities_count; i++)
                {
                    if (world->entities[i].x == x && world->entities[i].y == y) {
                        if (!world->entities[i].is_alive) break;

                        switch (world->entities[i].type) { 
                        case EntityRock:
                            buf_write(buffer, &idx, COLOR_BLUE "R" COLOR_RESET);
                            break;
                        case EntityTree:
                            buf_write(buffer, &idx, COLOR_GREEN "T" COLOR_RESET);
                            break;
                        case EntityHealbox:
                            buf_write(buffer, &idx, COLOR_GREEN "+" COLOR_RESET);
                            break;
                        case EntityMonster:
                            buf_write(buffer, &idx, COLOR_RED "M" COLOR_RESET);
                            break;
                        case EntityLadderDown:
                            buf_write(buffer, &idx, COLOR_RED "D" COLOR_RESET);
                            break;
                        case EntityLadderUp:
                            buf_write(buffer, &idx, COLOR_RED "U" COLOR_RESET);
                            break;
                        case EntityPlayer:
                            buf_write(buffer, &idx, COLOR_YELLOW "@" COLOR_RESET);
                            break;
                        }


                        entity_was_drawn = TRUE;
                        break;
                    }
                }
                if (entity_was_drawn) continue;
                
                if (get_bit(&(world->map[y][x]), MAP_BITMASK_WALL)) {
                    buf_write(buffer, &idx, COLOR_GRAY "#" COLOR_RESET);
                    continue;
                }
                else {
                    if (realtime_is_cell_creaking(world, x, y) && get_bit(&(world->map[y][x]), MAP_BITMASK_CREAKING_REVEALED)) {
                        buf_write(buffer, &idx, COLOR_GRAY "," COLOR_RESET);
                        continue;
                    }
                    else {
                        buf_write(buffer, &idx, COLOR_GRAY "." COLOR_RESET);
                        continue;
                    }
                }
                continue;
            }
            buffer[idx++] = '\n';
        }
        buffer[idx] = '\0';

        // 4. FLUSH
        printf("\033[H%s\n", buffer);
        print_adventure_hud(game_state);
        printf("\n[w] - Вверх   [s] - Вниз   [a] - Влево   [d] - Вправо   [l] - Фонарь   "); 

        Entity* exit = find_entity_trigger_by_pos(world, world->entities[world->entity_player_index].x, world->entities[world->entity_player_index].y);
        if (exit != NULL) {
            if (exit->type == EntityLadderUp)
                printf("\033[33m[q] - Выход\033[0m\n");
        }
        else {
            printf("                               \n");
        }
        printf("\n%s", special_message_buffer);

        fflush(stdout);

        // 5. TIMING (~30 FPS)
        sleep_ms(33);
    }
    free(buffer);

    realtime_free_world(world);

    restore_terminal();
    

    
    
    adv_result->level_depth = game_state->adventure_depth;
    if (player->stats.max_level_depth < adv_result->level_depth)
        player->stats.max_level_depth = adv_result->level_depth;
    realtime_adventure_diary(game_state, adv_result);

}




//Генерирует случайную карту и возвращает указатель на неё
uint8_t** realtime_generate_map(int* out_height, int* out_width) {
    uint8_t** map;
    int height = rand_range(MAP_MIN_SIZE, MAP_MAX_SIZE);
    int width = rand_range(MAP_MIN_SIZE, MAP_MAX_SIZE);

    // 1. Выделяем память под массив указателей (строк)
    map = (uint8_t**)calloc(height, sizeof(uint8_t*));
    // 2. В цикле выделяем память под каждую строку (столбцы)
    for (int i = 0; i < height; i++) {
        map[i] = (uint8_t*)calloc(width, sizeof(uint8_t));
    }

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
                set_bit(&map[y][x], MAP_BITMASK_WALL, TRUE);
                set_bit(&map[y][x], MAP_BITMASK_COLLISION, TRUE);
                continue;
            }
            if (rand_top(100) < 10) {
                set_bit(&map[y][x], MAP_BITMASK_CREAKING, TRUE);
                set_bit(&map[y][x], MAP_BITMASK_CREAKING_REVEALED, FALSE);
            }
            else {
                set_bit(&map[y][x], MAP_BITMASK_CREAKING, FALSE);
                set_bit(&map[y][x], MAP_BITMASK_CREAKING_REVEALED, FALSE);

            }

        }
    }

    *out_height = height;
    *out_width = width;
    return map;
}

//Вычищает из памяти
void realtime_free_map(uint8_t** map, int height, int width) {
    for (int y = 0; y < height; y++) {
        free(map[y]);
    }
    free(map);
}

//Возвращает указатель на мир с игроком
RealtimeWorld* realtime_get_world(GameState* game_state, uint8_t generate_up_ladder) {
    Player* player = game_state->player;
    RealtimeWorld* world = malloc(sizeof(RealtimeWorld));
    world->player = player;

    world->map = realtime_generate_map(&(world->map_height), &(world->map_width));
    const int intitial_entities_count = 16;
    
    
    world->entities = calloc(intitial_entities_count, sizeof(Entity));
    world->max_entities_count = intitial_entities_count;
    world->entities_count = 0;
    world->start_time = time(NULL);

    //Спавн Entity
    int rand_x, rand_y;
    realtime_get_random_empty_cell(world, &rand_x, &rand_y);
    world->entity_player_index = spawn_entity(world, entity_factory_get_player(player, rand_x, rand_y));

    
    int surface = world->map_height * world->map_width;

    //Лествичная система
    realtime_get_random_empty_cell(world, &rand_x, &rand_y);
    spawn_entity(world, entity_factory_get_default(EntityLadderDown, rand_x, rand_y));
    if (generate_up_ladder)
        realtime_get_random_empty_cell(world, &rand_x, &rand_y);
    spawn_entity(world, entity_factory_get_default(EntityLadderUp, rand_x, rand_y));

    //Камни
    for (int i = 0; i < rand_range(surface / 50,  surface / 10); i++)
    {
        realtime_get_random_empty_cell(world, &rand_x, &rand_y);
        spawn_entity(world, entity_factory_get_rock(rand_x, rand_y, 
            BASE_RESOURCE_HP_MULITPLIER * (game_state->adventure_depth - 1) + 30));
    }
    //Подземные деревья
    for (int i = 0; i < rand_range(surface / 50, surface / 10); i++)
    {
        realtime_get_random_empty_cell(world, &rand_x, &rand_y);
        spawn_entity(world, entity_factory_get_tree(rand_x, rand_y, 
            BASE_RESOURCE_HP_MULITPLIER * (game_state->adventure_depth - 1) + 20));
    }

    //Хилки
    for (int i = 0; i < rand_range(0, 1 + surface / 100); i++)
    {
        realtime_get_random_empty_cell(world, &rand_x, &rand_y);
        spawn_entity(world, entity_factory_get_default(EntityHealbox, rand_x, rand_y));
    }

    //Монстры
    for (int i = 0; i < rand_range(1, 5 + surface / 100); i++)
    {
        realtime_get_random_empty_cell(world, &rand_x, &rand_y);
        int hp = BASE_MONSTER_HP_MULITPLIER * (game_state->adventure_depth - 1) + 40;
        int defence = BASE_MONSTER_DEFENCE_MULITPLIER * (game_state->adventure_depth - 1) + 10;
        int attack = BASE_MONSTER_ATTACK_MULITPLIER * (game_state->adventure_depth - 1) + 10;

        spawn_entity(world, entity_factory_get_monster(rand_x, rand_y, hp, hp, attack, defence));
    }
    





    return world;
}

void realtime_free_world(RealtimeWorld* world) {

    free(world->entities);
    realtime_free_map(world->map, world->map_height, world->map_width);
    
    printf("Память структуры карты по адресу %p освобождена\n", world);
    free(world);
}


//Пытается сдвинуть сущность, учитывая коллизию. Изменяет world. Если получилось -> TRUE
uint8_t try_move_entity(RealtimeWorld* world, Entity* entity, int direction_x, int direction_y) {
    int pos_x = entity->x;
    int pos_y = entity->y;

    //Вообще из-за стен по краям этого никогда не случится, но всё же
    if (pos_x + direction_x < 0) return FALSE;
    if (pos_x + direction_x >= world->map_width) return FALSE;
    if (pos_y + direction_y < 0) return FALSE;
    if (pos_y + direction_y >= world->map_height) return FALSE;


    if (!get_bit(&(world->map[pos_y + direction_y][pos_x + direction_x]), MAP_BITMASK_COLLISION)) {
        set_bit(&world->map[entity->y][entity->x], MAP_BITMASK_COLLISION, FALSE);
        entity->x = pos_x + direction_x;
        entity->y = pos_y + direction_y;
        set_bit(&world->map[entity->y][entity->x], MAP_BITMASK_COLLISION, TRUE);
        return TRUE;
    }
    return FALSE;
}

int spawn_entity(RealtimeWorld* world, Entity entity) {
    if (world->entities_count == world->max_entities_count) {
        int old_capacity = world->max_entities_count;

        int new_capacity = old_capacity * 2;

        Entity* temp = realloc(world->entities, new_capacity * sizeof * world->entities);

        if (temp == NULL)
            return -1;

        world->entities = temp;
        world->max_entities_count = new_capacity;
    }
    world->entities[world->entities_count] = entity;

    if (is_trigger(entity.type))
        set_bit(&world->map[entity.y][entity.x], MAP_BITMASK_TRIGGER, TRUE);
    else
        set_bit(&world->map[entity.y][entity.x], MAP_BITMASK_COLLISION, TRUE);
    

    
    return world->entities_count++;
}

Entity* find_entity_by_pos(RealtimeWorld* world, int x, int y) {
    //Там вообще никого нет, нет даже смысла искать
    if (!get_bit(&world->map[y][x], MAP_BITMASK_COLLISION) && !get_bit(&world->map[y][x], MAP_BITMASK_TRIGGER)) return NULL;

    for (int i = 0; i < world->entities_count; i++) {
        if (world->entities[i].x == x && world->entities[i].y == y) {
            return &world->entities[i];
        }
    }
    return NULL;
}

Entity* find_entity_trigger_by_pos(RealtimeWorld* world, int x, int y) {
    //Там вообще никого нет, нет даже смысла искать
    if (!get_bit(&world->map[y][x], MAP_BITMASK_TRIGGER)) return NULL;

    for (int i = 0; i < world->entities_count; i++) {
        if (world->entities[i].x == x && world->entities[i].y == y && is_trigger(world->entities[i].type)) {
            return &world->entities[i];
        }
    }
    return NULL;
}

//ОЧЕНЬ ОПАСНО!!! Может изменить указатель world
uint8_t try_process_trigger(GameState* game_state, RealtimeWorld** pworld, int x, int y)
{
    RealtimeWorld* world = *pworld;
    Entity* entity = find_entity_trigger_by_pos(world, x, y);

    if (entity == NULL)
        return FALSE;

    switch (entity->type) {
    case EntityHealbox:
        if (entity->is_alive) {
            delta_hp(world->player, 25);
            entity->is_alive = FALSE;
        }
        entity->x = -1;
        entity->y = -1;
        emit_beep(440);
        game_state->advenure_result.healbox_taken++;
        game_state->player->stats.healbox_taken++;
        return TRUE;

    case EntityLadderDown:;
        int reward = BASE_GOLD_MULITPLIER * game_state->adventure_depth;
        float bonus = 1;
        if (game_state->player->lantern.light_mode == LIGHTMODE_BRIGHT)
            bonus = 1.5;

        game_state->player->gold += (int)((float)(reward)*bonus);
        game_state->current_hour++;
        time_t end_time = time(NULL);
        double speedrun_time = difftime(end_time, world->start_time);
        if (speedrun_time < game_state->player->stats.level_speedrun_record_seconds || game_state->player->stats.level_speedrun_record_seconds < 0) {
            game_state->player->stats.level_speedrun_record_seconds = speedrun_time;
        }
        realtime_next_floor(game_state, pworld, TRUE);
        return TRUE;
    }

    return FALSE;
}

void realtime_next_floor(GameState* game_state, RealtimeWorld** pworld, uint8_t generate_up_ladder) {
    RealtimeWorld* world = *pworld;
    Player* player = world->player;

    realtime_free_world(world);
    game_state->adventure_depth++;
    *pworld = realtime_get_world(game_state, generate_up_ladder);
    
    clear_screen();
}

uint8_t realtime_is_cell_collision_empty(RealtimeWorld* world, int x, int y) {
    if (get_bit(&world->map[y][x], MAP_BITMASK_COLLISION))
        return FALSE;
    return TRUE;
}

uint8_t realtime_is_cell_trigger_empty(RealtimeWorld* world, int x, int y) {
    if (get_bit(&world->map[y][x], MAP_BITMASK_TRIGGER))
        return FALSE;
    return TRUE;
}
uint8_t realtime_is_cell_empty(RealtimeWorld* world, int x, int y) {
    if (realtime_is_cell_collision_empty(world, x, y) 
        && realtime_is_cell_trigger_empty(world, x, y))
        return TRUE;
    return FALSE;
}

uint8_t realtime_get_first_empty_cell(RealtimeWorld* world, int* out_x, int* out_y) {
    for (int y = 0; y < world->map_height; y++)
    {
        for (int x = 0; x < world->map_width; x++)
        {
            if (realtime_is_cell_collision_empty(world, x, y)) {
                *out_x = x;
                *out_y = y;
                return TRUE;
            }
        }
    }

    *out_x = -1;
    *out_y = -1;
    return FALSE;
}

uint8_t realtime_get_random_empty_cell(RealtimeWorld* world, int* out_x, int* out_y) {
    int* x_tmp = calloc(world->map_width * world->map_height, sizeof(int));
    int* y_tmp = calloc(world->map_width * world->map_height, sizeof(int));

    int empty_count = 0;
    for (int y = 0; y < world->map_height; y++)
    {
        for (int x = 0; x < world->map_width; x++)
        {
            if (realtime_is_cell_empty(world, x, y)) {
                x_tmp[empty_count] = x;
                y_tmp[empty_count] = y;
                empty_count++;
            }
        }
    }
    if (empty_count == 0) {
        free(x_tmp);
        free(y_tmp);
        *out_x = -1;
        *out_y = -1;
        return FALSE;
    }

    int index = rand_top(empty_count);
    *out_x = x_tmp[index];
    *out_y = y_tmp[index];

    free(x_tmp);
    free(y_tmp);
    return TRUE;
}

uint8_t realtime_is_cell_creaking(RealtimeWorld* world, int x, int y) {
    if (get_bit(&(world->map[y][x]), MAP_BITMASK_CREAKING))
        return TRUE;
    return FALSE;
}



void realtime_adventure_diary(GameState* game_state, AdventureResult* adv_result) {
    //На экран и в файл
    FILE* fp = fopen("diary.txt", "a");
    FILE* stream = stdout;
    for (int i = 0; i < 2; i++) {
        fprintf(stream, "---- Итоги приключения от %d дня в %s ----\n", game_state->current_day, get_military_time(game_state->current_hour));
        fprintf(stream, "Фермер по имени   %s   обвиняется в:\n", game_state->player->username);
        fprintf(stream, "- Достижении этажа подземелья номер %d\n", adv_result->level_depth);
        fprintf(stream, "- Добыче камней в количестве %d шт.\n", adv_result->rocks_mined);
        fprintf(stream, "- Добыче деревьев в количестве %d шт.\n", adv_result->trees_mined);
        fprintf(stream, "- Использовании продукции компании" COLOR_GREEN " АПТЕЧКА (ТМ) " COLOR_RESET "в количестве %d шт.\n", adv_result->healbox_taken);

        if((adv_result->monsters_killed - 1) % 10 == 0)
            fprintf(stream, "- Убийстве  %d  монстра\n", adv_result->monsters_killed);
        else
            fprintf(stream, "- Убийстве  %d  монстров\n", adv_result->monsters_killed);

        if ((adv_result->monsters_spared - 1) % 10 == 0)
            fprintf(stream, "- Пощаде    %d  монстра\n", adv_result->monsters_spared);
        else
            fprintf(stream, "- Пощаде    %d  монстров\n", adv_result->monsters_spared);

        fprintf(stream, "----\n\n\n");

        if (i == 1) break;
        stream = fp;
    }

    fclose(fp);


}


void init_adventure_result(AdventureResult* adv_result) {
    adv_result->is_farmer_gospitalized = FALSE;
    adv_result->level_depth = 0;
    adv_result->healbox_taken = 0;
    adv_result->monsters_killed = 0;
    adv_result->monsters_spared = 0;
    adv_result->rocks_mined = 0;
    adv_result->trees_mined = 0;



}