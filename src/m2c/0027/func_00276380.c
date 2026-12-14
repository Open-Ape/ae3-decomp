#include "common.h"

typedef struct { u8 pad[0xFC]; void *skeleton; } Model;
typedef struct { u8 pad[0x1C]; Model *model; } Actor;
typedef struct { u128 a, b; } Name;

extern s32 func_0023C168(void *self, const Name *name);

s32 func_00276380(Actor *self, const Name *name, s32 mode)
{
    return func_0023C168(self->model->skeleton, name);
}
