#include <stdlib.h>

#include "raylib.h"

#include "buffer.h"
#include "editor.h"

void editor_load_font(Editor *e)
{
    Font font = LoadFontEx("thirdparty/Iosevka/Iosevka.ttf", e->font_size, e->codepoints, e->codepoints_count);
    if (IsFontValid(font)) {
        if (IsFontValid(e->font)) {
            UnloadFont(e->font);
        }
        e->font = font;
        SetTextureFilter(e->font.texture, TEXTURE_FILTER_BILINEAR);
    } else {
        exit(1);
    }
}

int editor_has_codepoint(Editor *e, int codepoint)
{
    for (int i = 0; i < e->codepoints_count; ++i) {
        if (e->codepoints[i] == codepoint) return 1;
    }
    return 0;
}

void editor_add_codepoint(Editor *e, int codepoint)
{
    if (!e->codepoints) {
        e->codepoints_cap = 512;
        e->codepoints = malloc(e->codepoints_cap * sizeof(int));
        for (int i = 32; i <= 126; ++i) {
            e->codepoints[e->codepoints_count++] = i;
        }
    }

    if (e->codepoints_count == e->codepoints_cap - 1) {
        e->codepoints_cap *= 1.5;
        e->codepoints = realloc(e->codepoints, e->codepoints_cap * sizeof(int));
    }

    e->codepoints[e->codepoints_count++] = codepoint;
    editor_load_font(e);
}

Editor *editor_create(void)
{
    Editor *e = malloc(sizeof(Editor));

    e->font = (Font){0};
    e->font_size = 24;
    e->codepoints = NULL;
    e->codepoints_count = 0;
    editor_load_font(e);

    e->win_width = 800;
    e->win_height = 600;

    e->buffer_width = e->win_width;
    e->buffer_height = e->win_height;

    e->text_color = WHITE;
    e->text_spacing_x = 0;
    e->text_spacing_y = 2;
    e->text_spacing_left  = 2;
    e->text_spacing_top   = 2;

    e->cur_pos.x = e->text_spacing_x;
    e->cur_pos.y = e->text_spacing_y;
    e->cur_ch = 0;
    e->cur_width = 0.0f;
    e->cur_move_first_line_height = 5;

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

static void editor_update_scroll(Editor *e)
{
    Buffer *b = e->buffer;
    int shift_down = e->cur_move_first_line_height - (e->buffer_height - e->cur_pos.y) / e->font_size;
    size_t line_beg;
    while (shift_down > 0) {
        line_beg = buffer_line_end(b, b->cur_first_line) + 1;
        if (line_beg >= buffer_length(b)) break;
        b->cur_first_line = line_beg;
        shift_down -= 1;
    }
    if (b->cur_first_line == 0) return;
    int shift_up = e->cur_move_first_line_height - e->cur_pos.y / e->font_size;
    line_beg = buffer_line_start(b, b->cur_first_line - 1);
    while (shift_up > 0) {
        b->cur_first_line = line_beg;
        if (b->cur_first_line == 0) break;
        line_beg = buffer_line_start(b, line_beg - 1);
        shift_up -= 1;
    }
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
    int codepoint = 0;
    float ch_width = 0.0f;
    int codepoint_bytes = 0;

    size_t logical_i = b->cur_first_line;
    size_t len = buffer_length(b);
    int cur_found = 0;

    while (logical_i < len) {
        if (pos.y > e->buffer_height) {
            break;
        }

        if (buffer_char_at(b, logical_i) == '\n') {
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

        codepoint = buffer_codepoint_at(b, logical_i, &codepoint_bytes);
        if (!editor_has_codepoint(e, codepoint)) {
            editor_add_codepoint(e, codepoint);
        }
        ch_width = editor_glyth_width(e, codepoint, scale_factor);

        if (ch_width + pos.x > e->buffer_width) {
            pos.x = e->text_spacing_left;
            pos.y += e->text_spacing_y + e->font_size;
            continue;
        }

        if (!cur_found && logical_i == b->cur) {
            e->cur_pos = pos;
            e->cur_width = ch_width + e->text_spacing_x;
            e->cur_ch = codepoint;
            cur_found = 1;
        }

        DrawTextCodepoint(e->font, codepoint, pos, e->font_size, e->text_color);

        pos.x += e->text_spacing_x + ch_width;
        logical_i += codepoint_bytes;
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
    editor_update_scroll(e);
    editor_draw_cursor(e);
}

void editor_increase_font_size(Editor *e)
{
    e->font_size += 1;
    editor_load_font(e);
}

void editor_decrease_font_size(Editor *e)
{
    if (e->font_size > 2) e->font_size -= 1;
    else return;
    editor_load_font(e);
}
