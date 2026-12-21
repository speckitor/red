#include <stdlib.h>

#include "raylib.h"

#include "buffer.h"
#include "editor.h"

Editor *editor_create(void)
{
    Editor *e = malloc(sizeof(Editor));    

    e->font = GetFontDefault();
    if (!IsFontValid(e->font)) exit(1);

    e->win_width = 800;
    e->win_height = 600;

    e->buffer_width = e->win_width;
    e->buffer_height = e->win_height;

    e->font_size = 20;
    e->text_color = WHITE;
    e->text_spacing_x = 2;
    e->text_spacing_y = 2;
    e->text_spacing_left  = 2;
    e->text_spacing_top   = 2;

    e->cur_pos.x = e->text_spacing_x;
    e->cur_pos.y = e->text_spacing_y;
    e->cur_ch = 0;
    e->cur_width = 0.0f;

    e->last_key = 0;
    e->key_pressed_time = 0; 

    return e;
}

void editor_update_buffer_size(Editor *e)
{
    e->buffer_width = e->win_width;
    e->buffer_height = e->win_height;
}

static float editor_glyth_width(Editor *e, int codepoint, float scale_factor)
{
    int index = GetGlyphIndex(e->font, codepoint);
    float width;
    if (e->font.glyphs[index].advanceX > 0) {
        width = e->font.glyphs[index].advanceX;
    } else {
        width = (e->font.recs[index].width + e->font.glyphs[index].offsetX);
    }

    return width * scale_factor;
}

static void editor_draw_cursor(Editor *e)
{
    DrawRectangle(e->cur_pos.x - e->text_spacing_y / 2.0f, e->cur_pos.y, e->cur_width, e->font_size, RED);
    if (e->cur_ch) {
        DrawTextCodepoint(e->font, e->cur_ch, e->cur_pos, e->font_size, e->text_color);
    }
}

static void editor_draw_buffer(Editor *e)
{
    Buffer *b = e->buffer;
    
    Vector2 pos = {
        .x = e->text_spacing_left,
        .y = e->text_spacing_top,
    };

    float scale_factor = e->font_size/(float)e->font.baseSize;
    float ch_width = 0.0f;

    size_t logical_i = 0;
    int cur_found = 0;

    for (size_t i = 0; i < b->cap - 1; ++i) { 
        if (pos.y > e->buffer_height) {
            break;
        }

        if (i == b->gap_beg) {
            i = b->gap_end;
            continue;
        }

        if (b->data[i] == '\n') {
            if (!cur_found && logical_i == b->cur) {
                e->cur_pos = pos;
                e->cur_width = 2;
                e->cur_ch = 0;
                cur_found = 1;
            }

            pos.x = e->text_spacing_left;
            pos.y += e->text_spacing_y + e->font_size;
            logical_i += 1;
            continue;
        }

        ch_width = editor_glyth_width(e, (int)b->data[i], scale_factor);

        if (ch_width + pos.x > e->buffer_width) {
            pos.x = e->text_spacing_left;
            pos.y += e->text_spacing_y + e->font_size;
            i -= 1;
            continue;
        }

        if (!cur_found && logical_i == b->cur) {
            e->cur_pos = pos;
            e->cur_width = ch_width + e->text_spacing_x;
            e->cur_ch = (unsigned char)b->data[i];
            cur_found = 1;
        }

        DrawTextCodepoint(e->font, (int)b->data[i], pos, e->font_size, e->text_color);

        pos.x += e->text_spacing_x + ch_width;
        logical_i += 1;
    }

    if (!cur_found) {
        e->cur_pos = pos;
        e->cur_width = 2;
        e->cur_ch = 0;
    }
}

void editor_draw(Editor *e)
{
    editor_draw_buffer(e);
    editor_draw_cursor(e);
}

void editor_increase_font_size(Editor *e)
{
    e->font_size += 1;
}

void editor_decrease_font_size(Editor *e)
{
    if (e->font_size > 2) e->font_size -= 1;
}
