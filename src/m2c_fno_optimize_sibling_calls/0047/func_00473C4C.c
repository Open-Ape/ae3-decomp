#include "common.h"

/* Inferred from the state and timer tests common to these handlers. */
typedef struct {
    u8 pad[0x58];
    s32 state;
    u8 gap[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[4];
    s32 elapsed;
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    s128 direction;
    u8 gap110[0x88];
    s32 counter;
    u8 gap19C[4];
    u8 active;
    u8 gap1A1[0x44F];
    u8 *owner;
    u8 gap5F4[0x1F0];
    f32 height, duration, progress, speed;
    u8 gap7F4[0xB8C];
    u8 part[0x24];
    u8 flags[4];
    s32 values[3];
} Object;

extern const char D_006BE610[];
void func_0010CD9C(void *);
void func_0010EFE0(void *, const char *);
void func_00104470(Object *, s32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
s128 func_001063BC(s128);
s32 func_0047439C(Object *, s32);
void func_001043E8(Object *, s32, u8);

/* matching device: -fno-optimize-sibling-calls retains the common return. */
void func_00473C4C(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0: {
        void *part = p->part;
        p->flags[3] = p->flags[2] = p->flags[1] = p->flags[0] = 0;
        p->values[2] = p->values[1] = p->values[0] = 0;
        func_0010CD9C(p->owner + 0x540);
        func_0010CD9C(p->owner + 0x620);
        p->duration = 2.0f;
        p->progress = 0.0f;
        p->speed = -p->height / p->duration;
        func_0010EFE0(p->handle, D_006BE610);
        p->active = 1;
        func_00104470(p, 1);
        p->disabled = 1;
        p->elapsed = 0;
        func_0010A73C(part, 1);
        func_0010A744(part, 1);
        p->direction = func_001063BC(p->pos);
        p->flags[2] = 0;
        break;
    }
    case 1: {
        p->counter = 0;
        p->active = 0;
        s32 next = func_0047439C(p, 0);
        p->flags[0] = 0;
        func_001043E8(p, next, 1);
        break;
    }
    case 2:
        break;
    }
}
