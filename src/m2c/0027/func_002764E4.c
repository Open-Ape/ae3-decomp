#include "common.h"

typedef struct { u8 pad[0xFC]; void *skeleton; } Model;
typedef struct { u8 pad[0x1C]; Model *model; } Actor;

extern s32 func_0023CE90(void *);

s32 func_002764E4(Actor *self)
{
    return func_0023CE90(self->model->skeleton);
}
