cmake_minimum_required(VERSION 3.10)
project(agenda C)
set(SOURCES
    main.c
    cadastros.c
)
add_executable(agenda ${SOURCES})