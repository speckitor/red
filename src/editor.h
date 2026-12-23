#ifndef _EDITOR_H_
#define _EDITOR_H_

#include "raylib.h"

#include "buffer.h"

typedef struct {
    Buffer *buffer;

    Font font;
    int font_size;

    int *codepoints;
    size_t codepoints_count, codepoints_cap;

    int text_spacing_x;
    int text_spacing_y;
    int text_spacing_left;
    int text_spacing_top;
    Color text_color;

    int win_width, win_height;
    int buffer_width, buffer_height;

    Vector2 cur_pos;
    int cur_ch;
    float cur_width;
    int cur_move_first_line_height;

    int last_key;
    float key_pressed_time;
} Editor;

Editor *editor_create(void);

void editor_update_buffer_size(Editor *e);
void editor_draw(Editor *e);

void editor_increase_font_size(Editor *e);
void editor_decrease_font_size(Editor *e);

#endif /* _EDITOR_H_ */
