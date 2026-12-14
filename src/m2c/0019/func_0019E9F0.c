#include "common.h"

typedef struct {
    u8 pad[0x24];
    f32 speed;
} Info;

typedef struct {
    u8 pad[0x28];
    Info *info;
    u8 pad2C[0x6F4 - 0x2C];
    f32 speed;
    u8 pad6F8[6];
    u8 flag;
} Actor;

typedef struct {
    u8 pad[4];
    Actor *actor;
} Obj;

s32 func_0018953C(Actor *, s32);

void func_0019E9F0(Obj *self) {
    Actor *a = self->actor;
    if (a->info != 0)
        a->speed = a->info->speed;
    if (a->flag)
        func_0018953C(a, 1);
    else
        func_0018953C(a, 4);
}
