#ifndef _KEYBINDING_H_
#define _KEYBINDING_H_

#include "buffer.h"
#include "editor.h"

enum {
    MOD_CTRL = 1 << 0,
    MOD_ALT = 1 << 1,
};

typedef void (*KeyAction)(Buffer *);

typedef struct {
    int mod;
    int key;
    KeyAction action;
} KeyBinding;

int keybinding_mods(void);
int check_keybinding(Editor *e, KeyBinding *kb);

#endif /* _KEYBINDING_H_ */
