//
// Created by Ade on 28/12/2026.
//

#include "ui.h"
#include <stdio.h>



static HANDLE h_out = NULL;
static HANDLE h_in = NULL;
static WORD default_attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

void ui_init(const char *window_title) {
    h_out = GetStdHandle(STD_OUTPUT_HANDLE);
    h_in = GetStdHandle(STD_INPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(h_out, &csbi)) {
        default_attr = csbi.wAttributes;

    }

    if (window_title != NULL) {
        SetConsoleTitleA(window_title);
    }

    SetConsoleOutputCP(CP_UTF8);
}

void ui_gotoxy(int x, int y) {
    if (x < 0) x = 0;
    if (y < 0) y = 0;

    COORD pos = {(short) x, (short) y};
    fflush(stdout);
    SetConsoleCursorPosition(h_out, pos);
}

void ui_set_cursor(int visible) {
    CONSOLE_CURSOR_INFO info;

    GetConsoleCursorInfo(h_out, &info);

    info.bVisible = (visible != 0) ? TRUE : FALSE;
    SetConsoleCursorInfo(h_out, &info);
}

void ui_set_color(WORD attributes) {
    fflush(stdout);
    SetConsoleTextAttribute(h_out, attributes);
}

void ui_reset_color(void) {
    ui_set_color(default_attr);
}

void ui_clear(void) {
    COORD home = {0, 0};
    DWORD tertulis = 0;

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(h_out, &csbi)) {
        return;
    }
    DWORD total_sel = csbi.dwSize.X * csbi.dwSize.Y;

    FillConsoleOutputCharacterA(h_out, ' ', total_sel, home, &tertulis);
    FillConsoleOutputAttribute(h_out, default_attr, total_sel, home, &tertulis);

    ui_reset_color();
    ui_gotoxy(0, 0);
}