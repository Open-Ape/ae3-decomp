#include "common.h"

typedef struct { s32 state; void *data; } Asset;
extern u32 func_003A74D8(void *);

s32 func_00253680(Asset *self)
{
    return (s32)func_003A74D8(self->data);
}
