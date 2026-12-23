#ifndef _BUFFER_H_
#define _BUFFER_H_

#include <stddef.h>
#include <stdio.h>

typedef struct Buffer Buffer;

struct Buffer {
    Buffer *next, *prev;

    const char *path;

    char *data;
    size_t cap;
    size_t gap_beg, gap_end;
    size_t cur, cur_line_expected;
    size_t cur_first_line;
};

Buffer *buffer_create(Buffer *prev);
Buffer *buffer_from_path(char *path);

void buffer_save(Buffer *b);

size_t buffer_length(Buffer *b);
size_t buffer_gap_length(Buffer *b);

size_t buffer_cur_from_logical(Buffer *b, size_t cur);

char buffer_char_at(Buffer *b, size_t cur);
int buffer_codepoint_at(Buffer *b, size_t cur, int *byte_count);

size_t buffer_line_start(Buffer *b, size_t cur);
size_t buffer_line_end(Buffer *b, size_t cur);
size_t buffer_cur_column(Buffer *b);

void buffer_cursor_move_left(Buffer *b);
void buffer_cursor_move_right(Buffer *b);
void buffer_cursor_move_up(Buffer *b);
void buffer_cursor_move_down(Buffer *b);

void buffer_cursor_move_left_word(Buffer *b);
void buffer_cursor_move_right_word(Buffer *b);
void buffer_cursor_move_up_paragrath(Buffer *b);
void buffer_cursor_move_down_paragrath(Buffer *b);

void buffer_cursor_move_line_start(Buffer *b);
void buffer_cursor_move_line_end(Buffer *b);

void buffer_insert_char(Buffer *b, char ch);
void buffer_cursor_new_line(Buffer *b);

void buffer_cursor_delete_char_after(Buffer *b);
void buffer_cursor_delete_char_before(Buffer *b);

#endif /* _BUFFER_H_ */
