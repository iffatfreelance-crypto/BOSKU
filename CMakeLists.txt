cmake_minimum_required(VERSION 3.15)
project(BOSKU C)
set(CMAKE_C_STANDARD 17)

file(GLOB_RECURSE SOURCES "src/*.c")
add_executable(bosku src/main.c
        src/core/models.h
        src/core/storage.h
        src/karyawan/karyawan.c
        src/login/login.c
        src/suku_cadang/suku_cadang.h
        src/suku_cadang/suku_cadang.c
        src/core/ui.c
        src/layanan/layanan.h
        src/layanan/layanan.c
        )

target_include_directories(bosku PRIVATE src)