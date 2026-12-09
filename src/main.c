#include "raylib.h"

#include "buffer.h"
#include "line.h"

static void draw_line(Buffer *b, Line *line)
{
    int x = 200, y = 80;
    int font_size = 50;
    line->data[line->gap_beg] = '\0';

    int bef_w = MeasureText(line->data, font_size);

    DrawText(line->data, x, y, font_size, WHITE);

    int cur_w = 10;
    size_t af_len = line->cap - line->gap_end - 1;
    if (af_len) {
        printf("%zu\n", af_len);
        char *beg = &line->data[line->gap_end+1];
        cur_w = MeasureText(TextFormat("%.*s", 1, beg), font_size);
        DrawRectangle(x + bef_w + font_size/10, y, cur_w, font_size, RED);
        DrawText(TextFormat("%.*s", af_len, beg), x + bef_w + font_size/10, y, font_size, WHITE);
    } else {
        DrawRectangle(x + bef_w, y, cur_w, font_size, RED);
    }
}

int main(void)
{
    Buffer *b = buffer_create();

    InitWindow(800, 600, "Red");

    int key;
    while (!WindowShouldClose()) {
        key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125)) {
                line_insert_char(b->line, (char)key);
                b->line_cur += 1;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE)) {
            line_delete_char_before(b->line);
        }

        if (IsKeyPressed(KEY_LEFT) && b->line_cur > 0) {
            b->line_cur -= 1;
            line_move_gap_left(b->line);
        }
        if (IsKeyPressed(KEY_RIGHT) && b->line_cur < b->line->cap - 1) {
            b->line_cur += 1;
            line_move_gap_right(b->line);
        }

        BeginDrawing();

        ClearBackground(BLACK);

        draw_line(b, b->line);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
