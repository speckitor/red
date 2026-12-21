#include "raylib.h"

#include "buffer.h"
#include "keybinding.h"
#include "editor.h"

#define LEN(a) sizeof((a))/sizeof((a)[0])

static KeyBinding keybindings[] = {
    {0, KEY_ENTER,     buffer_cursor_new_line},
    {0, KEY_BACKSPACE, buffer_cursor_delete_char_before},
    {0, KEY_DELETE,    buffer_cursor_delete_char_after},
    {0, KEY_LEFT,      buffer_cursor_move_left},
    {0, KEY_RIGHT,     buffer_cursor_move_right},
    {0, KEY_UP,        buffer_cursor_move_up},
    {0, KEY_DOWN,      buffer_cursor_move_down},
    {0, KEY_HOME,      buffer_cursor_move_line_start},
    {0, KEY_END,       buffer_cursor_move_line_end},

    {MOD_CTRL, KEY_S, buffer_save},
};

int main(void)
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "Red");

    Editor *e = editor_create();
    e->buffer = buffer_create(NULL);

    int key, mods;
    int shortcut_used, suppress_text;
    size_t i;
    while (!WindowShouldClose()) {
        shortcut_used = 0;
        for (i = 0; i < LEN(keybindings); ++i) {
            if (check_keybinding(e, &keybindings[i]) && keybindings[i].mod) {
                shortcut_used = 1;
            }
        }

        mods = keybinding_mods();
        suppress_text = shortcut_used || ((mods & MOD_CTRL) && !(mods & MOD_ALT));

        key = GetCharPressed();
        while (key > 0) {
            if (!suppress_text && (key >= 32) && (key <= 125)) {
                buffer_insert_char(e->buffer, (char)key);
            }

            key = GetCharPressed();
        }

        if (IsWindowResized()) {
            e->win_width = GetScreenWidth();
            e->win_height = GetScreenHeight();
            editor_update_buffer_size(e);
        }

        BeginDrawing();

        ClearBackground(BLACK);

        editor_draw(e);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
