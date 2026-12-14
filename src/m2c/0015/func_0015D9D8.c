#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 a;
    s32 b;
} Info;

typedef struct {
    u8 pad[0x48];
    Info *info;
} Obj;

s32 func_0015D8D4(Obj *);

s32 func_0015D9D8(Obj *self) {
    s32 r;
    if (func_0015D8D4(self) == 0) {
        r = -1;
    } else {
        Info *info = self->info;
        r = info->b + info->a;
    }
    return r;
}
