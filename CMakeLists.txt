cmake_minimum_required(VERSION 4.4)
project(FIRG C)

set(CMAKE_C_STANDARD 11)

add_executable(FIRG
        main.c
        dice.c
        dice.h
        character.c
        character.h
        spells.c
        spells.h
)
