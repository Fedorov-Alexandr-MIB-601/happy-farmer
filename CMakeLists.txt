cmake_minimum_required(VERSION 3.10)


# Название нашего проекта и язык программирования (C)
project(Happy-Farmer C)


# Говорим, где лежат наши заголовочные файлы (.h)
include_directories(include)


# Собираем исполняемый файл farm_game из всех исходников (.c)
add_executable(farm_game 
    src/main.c
    src/constants.c
    src/utils.c
    src/parser.c
    src/map.c
    src/player.c
    src/menu.c
    src/realtime.c
    src/entity.c
    src/fight.c
    src/qte.c
    src/stats.c
    src/serializer.c
)

# Для GCC или Clang - GPT-5.6 Luna
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(farm_game PRIVATE
        -g
        -O0
        -Wall
        -Wextra
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )

    target_link_options(farm_game PRIVATE
        -fsanitize=address,undefined
    )
endif()

# "Математические функции живут в отдельной библиотеке m — подключаем её" - Яндекс Алиса
target_link_libraries(farm_game PRIVATE m)
