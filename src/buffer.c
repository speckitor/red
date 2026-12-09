#include <stdlib.h>

#include "buffer.h"
#include "line.h"

Buffer *buffer_create(void)
{
    Buffer *b = malloc(sizeof(Buffer)); 
    b->lines = b->line = line_create_after(NULL);
    b->line_cur = 0;
}
