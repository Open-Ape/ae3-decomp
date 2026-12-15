#include "common.h"

typedef struct {
    u8 pad[0x34];
    s32 kind;
} Obj;

const char *func_00451284(Obj *self)
{
    const char *names[5] = { "FA-赤", "FA-緑", "FA-青", "FA-アルファ", "FA-power" };
    return names[self->kind];
}
