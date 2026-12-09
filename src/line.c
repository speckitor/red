#include <stdlib.h>

#include "line.h"

Line *line_create_after(Line *line)
{
    Line *new = malloc(sizeof(Line));
    new->cap = DEFAULT_LINE_CAP;
    new->data = malloc(new->cap * sizeof(char));
    new->gap_beg = 0;
    new->gap_end = new->cap - 1;
    if (!line) {
        new->prev = NULL;
        new->next = NULL;
    } else {
        new->prev = line;
        line->next = new;
        new->next = line->next ? line->next : NULL;
    }
    return new;
}

void line_insert_char(Line *line, char ch)
{
    line->data[line->gap_beg++] = ch;
}

void line_delete_char_after(Line *line)
{
    if (line->gap_end < line->cap - 1) line->gap_end++;
}

void line_delete_char_before(Line *line)
{
    if (line->gap_beg > 0) line->gap_beg--;
}

void line_move_gap_left(Line *line)
{
    if (line->gap_beg > 0) {
        line->data[line->gap_end--] = line->data[--line->gap_beg];
        printf("%s\n", line->data);
    }
}
void line_move_gap_right(Line *line)
{
    if (line->gap_end < line->cap - 1) {
        line->data[line->gap_beg++] = line->data[++line->gap_end];
    }
}
