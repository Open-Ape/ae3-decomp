#include "common.h"

typedef struct { s32 state; void *data; } Asset;
extern const char *func_003A74F0(void *, s32);

const char *func_00253698(Asset *self, s32 index)
{
    return func_003A74F0(self->data, index);
}
