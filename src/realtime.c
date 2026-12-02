#include "realtime.h"


#include "constants.h"
#include <stdio.h>
#include <stdlib.h>

#include <string.h>


#if defined(_WIN32)// для windows
#include <windows.h>
#include <conio.h>
#define sleep_ms(ms) Sleep(ms)

static DWORD WINAPI play_sound_async(LPVOID lpParam) {
    DWORD freq = (DWORD)(uintptr_t)lpParam;
    Beep(freq, 25);
    return 0;
}

void emit_beep(DWORD freq) {
#ifdef _WIN32
    HANDLE hThread = CreateThread(NULL, 0, play_sound_async, (LPVOID)(uintptr_t)freq, 0, NULL);
    if (hThread) CloseHandle(hThread);
#endif // _WIN32
}

uint64_t get_time_ms(void) {
    return (uint64_t)GetTickCount64();
}
#else // для линупсов
#define _POSIX_C_SOURCE 199309L
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

void sleep_ms(int ms) {
    struct timespec ts = { .tv_sec = ms / 1000, .tv_nsec = (ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

void emit_beep(uint32_t freq) {
    (void)freq;
    putchar('\a');
    fflush(stdout);
}

uint64_t get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}
#endif



// и ещё кусочек для невинды
#if !defined(_WIN32) 
static struct termios orig_termios;
static int orig_stdin_flags;

void init_terminal(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    orig_stdin_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    if (orig_stdin_flags != -1) {
        fcntl(STDIN_FILENO, F_SETFL, orig_stdin_flags | O_NONBLOCK);
    }
}

void restore_terminal(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);

    if (orig_stdin_flags != -1) {
        fcntl(STDIN_FILENO, F_SETFL, orig_stdin_flags);
    }

    printf(COLOR_RESET "\033[?25h\n");
}
#else
void init_terminal(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void restore_terminal(void) {
    printf(COLOR_RESET "\033[?25h\n");
}
#endif


char read_key(void) {
#if defined(_WIN32) // у винды _getch()
    if (_kbhit()) return (char)_getch();
    return 0;
#else // у линупса STDIN
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) > 0) return c;
    return 0;
#endif
}

// Вспомогательная функция для копирования строки в буфер отрисовки
static inline void buf_write(char* buf, int* idx, const char* str) {
    while (*str) {
        buf[(*idx)++] = *str++;
    }
}

#include "utils.h"
#include "player.h"

void realtime_adventure(GameState* game_state) {
    init_terminal();
    printf("\033[?25l\033[2J");

    game_state->adventure_depth = 0;

    Player* player = game_state->player;

    RealtimeWorld* world = realtime_get_world(player, TRUE);
    
    


    // Буфер увеличен до 32768 байт для хранения невидимых ANSI escape-байт
    char* buffer = malloc(32768 * sizeof(char));

    uint8_t running = TRUE;
    while (running) {
        uint64_t now = get_time_ms();

        // 1. INPUT
        char key = read_key();
        if (key == 'q' || key == 'Q') {
            Entity* exit = find_entity_trigger_by_pos(world, world->entity_player->x, world->entity_player->y);
            if (exit != NULL) {
                if (exit->type == EntityLadderUp)
                    running = FALSE;
            }
        }
        int x_dir = 0;
        int y_dir = 0;
        if (key == 'w' || key == 'W') { 
            x_dir = 0;
            y_dir = -1;
        }
        if (key == 'a' || key == 'A') {
            x_dir = -1;
            y_dir = 0;
        }
        if (key == 's' || key == 'S') {
            x_dir = 0;
            y_dir = 1;
        }
        if (key == 'd' || key == 'D') {
            x_dir = 1;
            y_dir = 0;
        }

        // 2. UPDATE
        if (try_move_entity(world, world->entity_player, x_dir, y_dir)) {
            delta_stamina(player, -1);
            delta_hp(player, -1);
            try_process_trigger(game_state, &world, world->entity_player->x, world->entity_player->y);
        }
        // 3. RENDER

        
        int idx = 0;

        for (int y = 0; y < world->map_height; y++) {
            for (int x = 0; x < world->map_width; x++) {

                uint8_t entity_was_drawn = FALSE;
                if (world->entity_player->x == x && world->entity_player->y == y) {
                    buf_write(buffer, &idx, COLOR_YELLOW "@" COLOR_RESET);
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
                        case EntityHealbox:
                            buf_write(buffer, &idx, COLOR_GREEN "+" COLOR_RESET);
                            break;
                        case EntityLadderDown:
                            buf_write(buffer, &idx, COLOR_RED "D" COLOR_RESET);
                            break;
                        case EntityLadderUp:
                            buf_write(buffer, &idx, COLOR_RED "U" COLOR_RESET);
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
                    buf_write(buffer, &idx, COLOR_GRAY "." COLOR_RESET);
                    continue;
                }
                continue;
            }
            buffer[idx++] = '\n';
        }
        buffer[idx] = '\0';

        // 4. FLUSH
        printf("\033[H%s\n", buffer);
        print_adventure_hud(game_state);

        fflush(stdout);

        // 5. TIMING (~30 FPS)
        sleep_ms(33);
    }
    free(buffer);

    realtime_free_world(world);

    restore_terminal();
    clearerr(stdin);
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
RealtimeWorld* realtime_get_world(Player* player, uint8_t generate_up_ladder) {
    RealtimeWorld* world = malloc(sizeof(RealtimeWorld));
    world->player = player;

    world->map = realtime_generate_map(&(world->map_height), &(world->map_width));
    const int intitial_entities_count = 16;
    
    
    world->entities = calloc(intitial_entities_count, sizeof(Entity));
    world->max_entities_count = intitial_entities_count;
    world->entities_count = 0;
    

    //Спавн Entity
    world->entity_player = spawn_entity(world, entity_factory_get_player(player, 3, 3));

    spawn_entity(world, entity_factory_get_rock(4, 4, 500));
    spawn_entity(world, entity_factory_get_default(EntityHealbox, 5, 5));
    spawn_entity(world, entity_factory_get_default(EntityLadderDown, 1, 1));
    if (generate_up_ladder)
        spawn_entity(world, entity_factory_get_default(EntityLadderUp, 2, 1));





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

Entity* spawn_entity(RealtimeWorld* world, Entity entity) {
    if (world->entities_count == world->max_entities_count) {
        world->max_entities_count *= 2;
        Entity* temp = realloc(world->entities, world->max_entities_count * sizeof(Entity));
        free(temp);
    }
    
    world->entities[world->entities_count] = entity;

    if (is_trigger(entity.type))
        set_bit(&world->map[entity.y][entity.x], MAP_BITMASK_TRIGGER, TRUE);
    else
        set_bit(&world->map[entity.y][entity.x], MAP_BITMASK_COLLISION, TRUE);
    

    

    return &world->entities[world->entities_count++];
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
        return TRUE;

    case EntityLadderDown: {
        Player* player = world->player;

        realtime_free_world(world);
        *pworld = realtime_get_world(player, TRUE);
        game_state->adventure_depth++;
        clear_screen();
        return TRUE;
    }
    }

    return FALSE;
}