cmake_minimum_required(VERSION 3.27)
project(trabalho_ed_1_2 C)

set(CMAKE_C_STANDARD 99)

add_executable(trabalho_ed_1_2 main.c
        lance.c
        lance.h
        usuarios.c
        produtos.c
        usuarios.h
        produtos.h)
