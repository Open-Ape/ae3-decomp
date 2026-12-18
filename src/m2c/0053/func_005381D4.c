#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Key;

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    s128 zw;
    /* matching device: pack the two scalar pairs in EE registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

/* The index wraps between 0 and 4. Each direction sets a 12-step counter. */
typedef struct {
    s32 obj[6];
    s32 counter;
    u8 active, reverse;
    s32 idx;
} Selection;

typedef struct {
    s32 pad;
    u32 buttons;
} PadState;

void *func_0038AA78(void *, s32);
s32 func_00362178(const Key *);
void func_0029D914(s32, s32, f32, v4si);
extern char D_00699D38[];
extern PadState D_006496F8;
extern Key D_006F3CB0, D_006F3CD0, D_006F3CF0, D_006F3D10, D_006F3D30;

/* matching device: keep each direction test as a separate byte comparison. */
static inline u8 directionIs(s32 d)
{
    return (int)func_0038AA78(D_00699D38, 4) == d;
}

s32 func_005381D4(Selection *self)
{
    Key key;

    func_0029D914(self->obj[self->idx], 0, 0.08f, Vec4(0, 0.02f, 0, 0));
    if (directionIs(1) && !self->active) {
        key = D_006F3CB0;
        func_00362178(&key);
forward:
        self->reverse = 0;
        self->active = 1;
        self->counter = 12;
        /* matching device: read the index after clearing the direction byte. */
        s32 index;
        asm("lw %0,%1" : "=r"(index) : "m"(self->idx), "m"(self->reverse));
        if (index == 4)
            self->idx = 0;
        else
            self->idx = index + 1;
    } else {
        u8 on = 1;
        if (directionIs(2) && !self->active) {
            key = D_006F3CD0;
            func_00362178(&key);
            self->active = on;
            self->reverse = on;
            self->counter = 12;
            if (self->idx == 0)
                self->idx = 4;
            else
                self->idx--;
        } else if (directionIs(4) && !self->active) {
            key = D_006F3CF0;
            func_00362178(&key);
            goto forward;
        } else {
            u8 enabled = 1;
            if (directionIs(3) && !self->active) {
                key = D_006F3D10;
                func_00362178(&key);
                self->active = enabled;
                self->reverse = enabled;
                self->counter = 12;
                if (self->idx == 0)
                    self->idx = 4;
                else
                    self->idx--;
            } else {
                /* matching device: address the pad before loading the button word. */
                PadState *pad = &D_006496F8;
                asm("" : "+r"(pad));
                u32 bits = pad->buttons;
                u32 a = bits & 0x100, b = bits & 0x40;
                if ((!!a | !!b) && !self->active) {
                    key = D_006F3D30;
                    func_00362178(&key);
                    return 9;
                }
            }
        }
    }
    return self->idx;
}
