#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "raylib.h"

#include "buffer.h"

#define DEFAULT_BUFFER_SIZE 1024 * 1024 * 16

static int stop_char(char ch)
{
    switch(ch) {
    case ' ':
    case '\t':
    case '\n':
    case '`':
    case '~':
    case '!':
    case '@':
    case '#':
    case '$':
    case '%':
    case '^':
    case '&':
    case '*':
    case '(':
    case ')':
    case '-':
    case '_':
    case '=':
    case '+':
    case '[':
    case ']':
    case '{':
    case '}':
    case '\\':
    case '|':
    case ';':
    case ':':
    case '\'':
    case '\"':
    case '/':
    case '.':
    case '>':
    case ',':
    case '<':
        return 1;
    default:
        return 0;
    }
}

Buffer *buffer_create(Buffer *prev)
{
    Buffer *b = malloc(sizeof(Buffer));

    b->path = NULL;

    b->cap = DEFAULT_BUFFER_SIZE;
    b->data = malloc(b->cap * sizeof(char));
    b->data[b->cap-1] = '\0';
    b->gap_beg = 0;
    b->gap_end = b->cap - 2;
    b->cur = b->cur_line_expected = b->cur_first_line = 0;

    return b;
}

Buffer *buffer_from_path(char *path)
{
    Buffer *b = malloc(sizeof(Buffer));

    b->path = path;

    b->cur = b->cur_line_expected = b->cur_first_line = 0;

    FILE *f = fopen(path, "r");
    if (!f) {
        b->cap = DEFAULT_BUFFER_SIZE;
        b->data = malloc(b->cap * sizeof(char));
        b->data[b->cap-1] = '\0';
        b->gap_beg = 0;
        b->gap_end = b->cap - 2;
        return b;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return b;
    }

    long len = ftell(f);
    if (len < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);
    size_t size = (size_t)len;
    b->cap = size * 1.5;
    b->data = malloc(b->cap * sizeof(char));

    size_t nread = fread(b->data, 1, size, f);
    b->data[b->cap - 1] = '\0';
    b->gap_beg = nread;
    b->gap_end = b->cap - 2;

    return b;
}

void buffer_save(Buffer *b)
{
    FILE *f = fopen(b->path, "wb");
    if (!f) return;

    size_t pref_len = b->gap_beg;
    size_t suff_len = b->cap - b->gap_end - 2;
    if (fwrite(b->data, 1, pref_len, f) != pref_len ||
        fwrite(&b->data[b->gap_end + 1], 1, suff_len, f) != suff_len) {
        fclose(f);
        return;
    }

    if (fclose(f) != 0) return;
}

size_t buffer_length(Buffer *b)
{
    return b->gap_beg + (b->cap - b->gap_end - 2);
}

size_t buffer_gap_length(Buffer *b)
{
    return b->gap_end - b->gap_beg + 1;
}

size_t buffer_cur_from_logical(Buffer *b, size_t cur)
{
    return cur < b->gap_beg ? cur : cur + buffer_gap_length(b);
}

char buffer_char_at(Buffer *b, size_t cur)
{
    return b->data[buffer_cur_from_logical(b, cur)];
}

int buffer_codepoint_at(Buffer *b, size_t cur, int *byte_count)
{
    unsigned char bytes[5] = {0};
    size_t len = buffer_length(b);
    for (int i = 0; i < 4 && cur + i < len; ++i) {
        bytes[i] = (unsigned char)buffer_char_at(b, cur + i);
    }
    return GetCodepointNext((const char *)bytes, byte_count);
}

size_t buffer_line_start(Buffer *b, size_t cur)
{
    while (cur > 0 && buffer_char_at(b, cur - 1) != '\n') {
        cur -= 1;
    }
    return cur;
}

size_t buffer_line_end(Buffer *b, size_t cur)
{
    size_t len = buffer_length(b);
    while (cur < len && buffer_char_at(b, cur) != '\n') {
        cur += 1;
    }
    return cur;
}

size_t buffer_cur_column(Buffer *b)
{
    return b->cur - buffer_line_start(b, b->cur);
}

void buffer_cursor_move_left(Buffer *b)
{
    if (b->cur && buffer_char_at(b, b->cur - 1) != '\n') {
        b->cur -= 1;
    }
    b->cur_line_expected = buffer_cur_column(b);
}

void buffer_cursor_move_right(Buffer *b)
{
    if (b->cur < buffer_length(b) && buffer_char_at(b, b->cur) != '\n') {
        b->cur += 1;
    }
    b->cur_line_expected = buffer_cur_column(b);
}

void buffer_cursor_move_up(Buffer *b)
{
    size_t start = buffer_line_start(b, b->cur);
    if (start == 0) return;

    size_t prev_end = start - 1;
    size_t prev_start = buffer_line_start(b, prev_end);
    size_t prev_len = prev_end - prev_start;
    size_t col = b->cur_line_expected;

    b->cur = prev_start + (col < prev_len ? col : prev_len);
}

void buffer_cursor_move_down(Buffer *b)
{
    size_t len = buffer_length(b);
    size_t end = buffer_line_end(b, b->cur);
    if (end >= len) return;

    size_t next_start = end + 1;
    size_t next_end = buffer_line_end(b, next_start);
    size_t next_len = next_end - next_start;
    size_t col = b->cur_line_expected;

    b->cur = next_start + (col < next_len ? col : next_len);
}

void buffer_cursor_move_left_word(Buffer *b)
{
    if (stop_char(buffer_char_at(b, b->cur)) && b->cur) b->cur -= 1;
    while (b->cur > 0 && !stop_char(buffer_char_at(b, b->cur))) {
        b->cur -= 1;
    }
}

void buffer_cursor_move_right_word(Buffer *b)
{
    size_t len = buffer_length(b);
    if (stop_char(buffer_char_at(b, b->cur)) && b->cur < len) b->cur += 1;
    while (b->cur < len && !stop_char(buffer_char_at(b, b->cur))) {
        b->cur += 1;
    }
}

void buffer_cursor_move_up_paragrath(Buffer *b)
{
}

void buffer_cursor_move_down_paragrath(Buffer *b)
{
}

void buffer_cursor_move_line_start(Buffer *b)
{
    size_t start = buffer_line_start(b, b->cur);
    b->cur = start;
    b->cur_line_expected = buffer_cur_column(b);
}

void buffer_cursor_move_line_end(Buffer *b)
{
    size_t end = buffer_line_end(b, b->cur);
    b->cur = end;
    b->cur_line_expected = buffer_cur_column(b);
}

static void buffer_sync_cursor_gap(Buffer *b)
{
    size_t n;
    if (b->cur < b->gap_beg) {
        n = b->gap_beg - b->cur;
        b->gap_beg = b->cur;
        b->gap_end -= n;
        memmove(&b->data[b->gap_end + 1], &b->data[b->cur], n);
    } else if (b->cur > b->gap_beg) {
        n = b->cur - b->gap_beg;
        memmove(&b->data[b->gap_beg], &b->data[b->gap_end + 1], n);
        b->gap_end += n;
        b->gap_beg = b->cur;
    }
}

void buffer_insert_char(Buffer *b, char ch)
{
    buffer_sync_cursor_gap(b);
    b->data[b->gap_beg++] = ch;
    b->cur += 1;
    b->cur_line_expected = buffer_cur_column(b);
}

void buffer_cursor_new_line(Buffer *b)
{
    buffer_insert_char(b, '\n');
}

void buffer_cursor_delete_char_after(Buffer *b)
{
    buffer_sync_cursor_gap(b);
    if (b->gap_end + 2 < b->cap) {
        b->gap_end++;
    }
    b->cur_line_expected = buffer_cur_column(b);
}

void buffer_cursor_delete_char_before(Buffer *b)
{
    buffer_sync_cursor_gap(b);
    if (b->gap_beg) {
        b->gap_beg -= 1;
        b->cur -= 1;
    }
    b->cur_line_expected = buffer_cur_column(b);
}
