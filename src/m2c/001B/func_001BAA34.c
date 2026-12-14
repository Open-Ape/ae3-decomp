#include "common.h"

typedef struct {
    u8 pad[0x40];
    s128 pos;
} Frame;

typedef struct {
    u8 pad[0x38];
    Frame *frame;
    u8 pad3C[0x370 - 0x3C];
    u8 target[0x10];
    s32 busy;
    u8 pad384[0x6ED - 0x384];
    u8 flag;
} Actor;

extern void *D_00647B84;
void *func_0021D898(void *, s128);
void func_00186E3C(void *, void *, s128 *);
s32 func_00180CD4(Actor *, s32);

void func_001BAA34(s32 a0, s32 a1, Actor *self) {
    void *target = self->target;
    if (self->busy == 0) {
        void *hit = func_0021D898(D_00647B84, self->frame->pos);
        if (hit != 0) {
            s128 pos = self->frame->pos;
            func_00186E3C(target, hit, &pos);
        }
    }
    self->flag = 0;
    func_00180CD4(self, 9);
}
