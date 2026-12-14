#include "common.h"

typedef struct {
    void *vtbl;
} Callback;

typedef struct {
    u8 pad[4];
    s32 active;
} Info;

typedef struct {
    Info *info;
    u8 done;
    u8 pad5[0x1B];
    u8 list[4];
} Obj;

extern u8 D_006B32C0[];
void func_005A3D40(void *, Callback *);

void func_0033BD9C(Obj *self) {
    if (self->info->active) {
        Callback cb;
        cb.vtbl = D_006B32C0;
        func_005A3D40(self->list, &cb);
        self->done = 1;
    }
}
