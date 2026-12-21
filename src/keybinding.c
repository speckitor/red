#include "raylib.h"

#include "editor.h"
#include "keybinding.h"

int keybinding_mods(void)
{
    int mod = 0;

    if (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) {
        mod |= MOD_CTRL;
    }
    if (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)) {
        mod |= MOD_ALT;
    }

    return mod;
}

static int key_input(Editor *e, KeyBinding *kb)
{
    float dt = GetFrameTime();
    int count = 0;

    if (keybinding_mods() != kb->mod) {
        return 0;
    }

    if (IsKeyPressed(kb->key)) {
        count = 1;
        e->last_key = kb->key;
        e->key_pressed_time = dt;
    } else if (IsKeyDown(kb->key) && kb->key == e->last_key) {
        e->key_pressed_time += dt;
        while (e->key_pressed_time > 0.3f) {
            count += 1;
            e->key_pressed_time -= 0.03f;
        }
    }

    return count;
}

int check_keybinding(Editor *e, KeyBinding *kb)
{
    int rep = key_input(e, kb);
    int acted = 0;

    while (rep) {
        if (kb->action_type == BUFFER_ACTION) {
            kb->buffer_action(e->buffer);
        } else if (kb->action_type == EDITOR_ACTION) {
            kb->editor_action(e);
        }
        rep -= 1;
        acted = 1;
    }

    return acted;
}
