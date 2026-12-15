#include "common.h"

typedef struct {
    u8 pad0[0x58];
    s32 state;
    u8 pad5C[0x594];
    u8 *owner;
    u8 pad5F4[0x90];
    f32 f684;
} Obj;

void func_0010CD14(void *);
void func_001043E8(Obj *, s32, s32);

void func_0046E594(Obj *p)
{
    s32 two = 2;

    if (p->state != 1 && p->state != two && p->state != 0x12) {
        if (p->f684 < 0.0f) {
            func_0010CD14(p->owner + 0x21B0);
            return;
        }
    }
    if (p->state == 0x12 && p->f684 < 0.0f) {
        func_001043E8(p, 0, 1);
    }
}
