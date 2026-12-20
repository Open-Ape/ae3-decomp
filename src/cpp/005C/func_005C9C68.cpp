#include "common.h"

struct Matrix {
    u128 m[4];
};

/* Entry stride and vector offsets inferred from the six indexed calls. */
struct Entry {
    u128 pos;
    u128 rot;
    u128 size;
    u8 pad30[0x40];
};

struct Self {
    u8 pad0[0x30];
    u128 pos;
    u8 pad40[0x310 - 0x40];
    u128 home;
    u8 pad320[0x480 - 0x320];
    s32 handle;
    u8 flag;
    u8 pad485[0x730 - 0x485];
    u8 active[0x10];
    Entry entries[6];
};

extern "C" {
void func_003785C8(s32);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, u128);
void func_0028572C(s32, u128, Matrix *, u128, Self *, s32);
void func_005CA998(Self *);
}

extern "C" void func_005C9C68(Self *self)
{
    s32 i;

    self->flag = 0;
    self->pos = self->home;
    func_003785C8(self->handle);
    for (i = 0; i < 6; i++) {
        if (self->active[i]) {
            Matrix copy;
            Matrix m;
            u128 rot = self->entries[i].rot;
            func_00441F40(&m);
            copy = *func_00359E74(&m, rot);
            func_0028572C(1, self->entries[i].pos, &copy, self->entries[i].size, self, i + 100);
        }
    }
    func_005CA998(self);
}
