#ifndef _LINE_H
#define _LINE_H

#define DEFAULT_LINE_CAP 512

#include <stddef.h>
#include <stdio.h>

typedef struct Line Line;

struct Line {
    Line *prev, *next;
    char *data;
    size_t cap;
    size_t gap_beg, gap_end;
};

Line *line_create_after(Line *line);
void line_create_before(Line *line);

void line_insert_char(Line *line, char ch);

void line_delete_char_after(Line *line);
void line_delete_char_before(Line *line);

void line_move_gap_left(Line *line);
void line_move_gap_right(Line *line);

#endif /* _LINE_H */
