#ifndef _KEYBINDING_H_
#define _KEYBINDING_H_

#include "buffer.h"
#include "editor.h"

enum {
    MOD_CTRL = 1 << 0,
    MOD_ALT = 1 << 1,
};

enum {
    BUFFER_ACTION,
    EDITOR_ACTION,
};

typedef void (*KeyBufferAction)(Buffer *);
typedef void (*KeyEditorAction)(Editor *);

typedef struct {
    int mod;
    int key;
    int action_type;
    KeyBufferAction buffer_action;
    KeyEditorAction editor_action;
} KeyBinding;

int keybinding_mods(void);
int check_keybinding(Editor *e, KeyBinding *kb);

#endif /* _KEYBINDING_H_ */
