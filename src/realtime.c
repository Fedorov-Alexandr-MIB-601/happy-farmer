#include "realtime.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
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

// ANSI эскейп-коды цветов
#define COLOR_RESET   "\033[0m"
#define COLOR_GRAY    "\033[90m" // Стены
#define COLOR_YELLOW  "\033[93m" // Игрок
#define COLOR_GREEN   "\033[92m" // Сущность
#define COLOR_CYAN    "\033[96m" // Ледяное кольцо
#define COLOR_BLUE    "\033[94m" // Замороженная сущность

#define MAP_WIDTH 24
#define MAP_HEIGHT 12
#define COOLDOWN_MS 5000
#define FREEZE_DURATION_MS 2500
#define RING_DURATION_MS 250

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

    Player* player = game_state->player;
    World* world = get_world(player, TRUE);

    bool running = true;

    while (running) {
        uint64_t now = get_time_ms();

        // 1. INPUT
        char key = read_key();
        if (key == 'q' || key == 'Q') running = false;
        if (key == 'w' || key == 'W') { 
            try_move_player(world, 0, -1);
        }
        if (key == 'a' || key == 'A') {
            try_move_player(world, -1, 0);
        }
        if (key == 's' || key == 'S') {
            try_move_player(world, 0, 1);
        }
        if (key == 'd' || key == 'D') {
            try_move_player(world, 1, 0);
        }
        // 2. UPDATE

        // 3. RENDER

        // Буфер увеличен до 4096 байт для хранения невидимых ANSI escape-байт
        char buffer[4096];
        int idx = 0;

        for (int y = 0; y < world->map_height; y++) {
            for (int x = 0; x < world->map_width; x++) {
                if (player->x == x && player->y == y) {
                    buf_write(buffer, &idx, COLOR_YELLOW "@" COLOR_RESET);
                    continue;
                }
                buffer[idx++] = world->map[y][x];
                continue;
                buffer[idx++] = ' ';
            }
            buffer[idx++] = '\n';
        }
        buffer[idx] = '\0';

        // 4. FLUSH
        printf("\033[H%s\n", buffer);

        fflush(stdout);

        // 5. TIMING (~30 FPS)
        sleep_ms(33);
    }

    restore_terminal();
    clearerr(stdin);
}

int main_realtime(void) {
    init_terminal();
    printf("\033[?25l\033[2J");

    int player_x = 5, player_y = 5;
    int entity_x = 15, entity_y = 6;

    uint64_t last_cast_time = 0;
    uint64_t ring_end_time = 0;
    uint64_t freeze_end_time = 0;
    uint64_t last_entity_move = get_time_ms();

    bool running = true;

    while (running) {
        uint64_t now = get_time_ms();

        // 1. INPUT
        char key = read_key();
        if (key == 'q' || key == 'Q') running = false;

        int prev_x = player_x;
        int prev_y = player_y;

        if ((key == 'w' || key == 'W') && player_y > 1) player_y--;
        if ((key == 's' || key == 'S') && player_y < MAP_HEIGHT - 2) player_y++;
        if ((key == 'a' || key == 'A') && player_x > 1) player_x--;
        if ((key == 'd' || key == 'D') && player_x < MAP_WIDTH - 2) player_x++;

        if (player_x != prev_x || player_y != prev_y) {
            emit_beep(700 + (rand() % 100) - 50);
        }

        if ((key == 'e' || key == 'E') && (now - last_cast_time >= COOLDOWN_MS)) {
            last_cast_time = now;
            ring_end_time = now + RING_DURATION_MS;
            emit_beep(1200 + (rand() % 100) - 50);

            int dx = abs(entity_x - player_x);
            int dy = abs(entity_y - player_y);
            if (dx <= 1 && dy <= 1) {
                freeze_end_time = now + FREEZE_DURATION_MS;
            }
        }

        // 2. ENTITY UPDATE
        bool is_frozen = (now < freeze_end_time);
        if (!is_frozen && (now - last_entity_move >= 250)) {
            last_entity_move = now;
            int dir = rand() % 4;
            if (dir == 0 && entity_y > 1) entity_y--;
            if (dir == 1 && entity_y < MAP_HEIGHT - 2) entity_y++;
            if (dir == 2 && entity_x > 1) entity_x--;
            if (dir == 3 && entity_x < MAP_WIDTH - 2) entity_x++;
        }

        // 3. RENDER
        bool ring_active = (now < ring_end_time);

        // Буфер увеличен до 4096 байт для хранения невидимых ANSI escape-байт
        char buffer[4096];
        int idx = 0;

        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                // Серые стены
                if (y == 0 || y == MAP_HEIGHT - 1 || x == 0 || x == MAP_WIDTH - 1) {
                    buf_write(buffer, &idx, COLOR_GRAY "#" COLOR_RESET);
                    continue;
                }

                // Желтый игрок
                if (x == player_x && y == player_y) {
                    buf_write(buffer, &idx, COLOR_YELLOW "@" COLOR_RESET);
                    continue;
                }

                // Синее/Голубое ледяное кольцо
                int dx = abs(x - player_x);
                int dy = abs(y - player_y);
                if (ring_active && (dx <= 1 && dy <= 1) && !(dx == 0 && dy == 0)) {
                    buf_write(buffer, &idx, COLOR_CYAN "*" COLOR_RESET);
                    continue;
                }

                // Зеленая сущность (или Синяя 'X', если заморожена)
                if (x == entity_x && y == entity_y) {
                    if (is_frozen) {
                        buf_write(buffer, &idx, COLOR_BLUE "X" COLOR_RESET);
                    }
                    else {
                        buf_write(buffer, &idx, COLOR_GREEN "s" COLOR_RESET);
                    }
                    continue;
                }

                buffer[idx++] = ' ';
            }
            buffer[idx++] = '\n';
        }
        buffer[idx] = '\0';

        // Статусная строка с цветными индикаторами
        char status_bar[128];
        if (now - last_cast_time < COOLDOWN_MS) {
            double remain = (double)(COOLDOWN_MS - (now - last_cast_time)) / 1000.0;
            snprintf(status_bar, sizeof(status_bar), COLOR_GRAY "[CD: %.1fs]" COLOR_RESET, remain);
        }
        else {
            snprintf(status_bar, sizeof(status_bar), COLOR_GREEN "[READY]" COLOR_RESET);
        }

        char freeze_bar[128] = "";
        if (is_frozen) {
            double f_remain = (double)(freeze_end_time - now) / 1000.0;
            snprintf(freeze_bar, sizeof(freeze_bar), " | " COLOR_CYAN "Entity FROZEN (%.1fs)" COLOR_RESET, f_remain);
        }

        // 4. FLUSH
        printf("\033[H%sSkill [E]: %s%s\nControls: WASD | Quit: Q\n", buffer, status_bar, freeze_bar);
        
        fflush(stdout);

        // 5. TIMING (~30 FPS)
        sleep_ms(33);
    }
    
    restore_terminal();
    clearerr(stdin);
    return 0;
}

