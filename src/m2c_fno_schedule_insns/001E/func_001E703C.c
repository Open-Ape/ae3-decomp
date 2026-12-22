/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 count;
    s32 time;
#ifdef VERSION_SCPS_15096
    u8 pad18[0x114 - 0x18];
#else
    u8 pad18[0x11C - 0x18];
#endif
    f32 x;
    f32 y;
#ifdef VERSION_SCPS_15096
    u8 pad124[0x248 - 0x11C];
#else
    u8 pad124[0x248 - 0x124];
#endif
    s32 state;
} Track;

typedef struct {
    u8 pad[0x18];
    Track *track;
} Obj;

void func_004CB46C(Track *);

void func_001E703C(Obj *self) {
    Track *t;
    func_004CB46C(self->track);
    t = self->track;
    f32 zero = 0.0f;

    t->x = zero;
    t->state = 0;
    t->count++;
    t->y = zero;
    /* matching device: preserve the neighboring load and store order. */
    __asm__ volatile("" ::: "memory");
    t->time = 0;
}
