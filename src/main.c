#include "raylib.h"

#include "buffer.h"
#include "keybinding.h"
#include "editor.h"

#define LEN(a) sizeof((a))/sizeof((a)[0])

static KeyBinding keybindings[] = {
    {0, KEY_ENTER,     BUFFER_ACTION, buffer_cursor_new_line, NULL},
    {0, KEY_BACKSPACE, BUFFER_ACTION, buffer_cursor_delete_char_before, NULL},
    {0, KEY_DELETE,    BUFFER_ACTION, buffer_cursor_delete_char_after, NULL},
    {0, KEY_LEFT,      BUFFER_ACTION, buffer_cursor_move_left, NULL},
    {0, KEY_RIGHT,     BUFFER_ACTION, buffer_cursor_move_right, NULL},
    {0, KEY_UP,        BUFFER_ACTION, buffer_cursor_move_up, NULL},
    {0, KEY_DOWN,      BUFFER_ACTION, buffer_cursor_move_down, NULL},
    {0, KEY_HOME,      BUFFER_ACTION, buffer_cursor_move_line_start, NULL},
    {0, KEY_END,       BUFFER_ACTION, buffer_cursor_move_line_end, NULL},

    {MOD_CTRL, KEY_H, BUFFER_ACTION, buffer_cursor_move_left, NULL},
    {MOD_CTRL, KEY_L, BUFFER_ACTION, buffer_cursor_move_right, NULL},

    {MOD_CTRL, KEY_J, BUFFER_ACTION, buffer_cursor_move_down, NULL},
    {MOD_CTRL, KEY_K, BUFFER_ACTION, buffer_cursor_move_up, NULL},

    {MOD_ALT, KEY_H, BUFFER_ACTION, buffer_cursor_move_left_word, NULL},
    {MOD_ALT, KEY_L, BUFFER_ACTION, buffer_cursor_move_right_word, NULL},

    {MOD_ALT, KEY_J, BUFFER_ACTION, buffer_cursor_move_down_paragrath, NULL},
    {MOD_ALT, KEY_K, BUFFER_ACTION, buffer_cursor_move_up_paragrath, NULL},

    {MOD_CTRL, KEY_S, BUFFER_ACTION, buffer_save, NULL},

    {MOD_CTRL, KEY_EQUAL, EDITOR_ACTION, NULL, editor_increase_font_size},
    {MOD_CTRL, KEY_MINUS, EDITOR_ACTION, NULL, editor_decrease_font_size},
};

int main(int argc, char **argv)
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "Red");

    Editor *e = editor_create();

    if (argc == 2) {
        e->buffer = buffer_from_path(argv[1]);
    } else {
        e->buffer = buffer_create(NULL);
    }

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
