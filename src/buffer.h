#ifndef _BUFFER_H_
#define _BUFFER_H_

#include <stddef.h>
#include <stdio.h>

#include "line.h"

typedef struct {
    FILE *f;

    Line *lines;

    Line *line;
    size_t line_cur;
} Buffer;

Buffer *buffer_create(void);

#endif /* _BUFFER_H_ */
