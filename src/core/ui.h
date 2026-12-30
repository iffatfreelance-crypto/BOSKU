#ifndef BOSKU_UI_H
#define BOSKU_UI_H

#include <windows.h>


typedef enum {
    UI_KEY_NONE = 0,
    UI_KEY_UP,
    UI_KEY_DOWN,
    UI_KEY_LEFT,
    UI_KEY_RIGHT,
    UI_KEY_ENTER,
    UI_KEY_ESC,
    UI_KEY_TAB,
    UI_KEY_BACKSPACE,
    UI_KEY_CHAR
} UiKeyType;

#define UI_CLR_TEXT (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY)
#define UI_CLR_MUTED FOREGROUND_INTENSITY
#define UI_CLR_ACCENT (BACKGROUND_BLUE | BACKGROUND_GREEN | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY)
#define UI_CLR_SUCCESS (FOREGROUND_GREEN | FOREGROUND_INTENSITY)
#define UI_CLR_ERROR (FOREGROUND_RED | FOREGROUND_INTENSITY)
#define UI_CLR_WARN (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY)

typedef struct {
    UiKeyType type;
    char      ch;   // terisi jika type == UI_KEY_CHAR
} UiKey;

void ui_init(const char *window_title);
void ui_get_size(int *width, int *height);
void ui_gotoxy(int x, int y);
void ui_set_color(WORD attributes);
void ui_reset_color(void);
void ui_set_cursor(int visible);
void ui_clear(void);

void ui_clear_rect(int x, int y, int w, int h);
void ui_draw_box(int x, int y, int w, int h, const char *title);
void ui_print_at(int x, int y, const char *text);

UiKey ui_read_key(void);
int   ui_input_text(int x, int y, int max_len, char *buf, int is_password);

#endif // BOSKU_UI_H
