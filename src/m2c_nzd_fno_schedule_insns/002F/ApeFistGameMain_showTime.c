/* matching device: -fno-schedule-insns preserves the retail instruction order. */
#include "common.h"

typedef struct {
    u8 pad0[0x4D8];
    f32 ones;
    f32 tens;
    u8 pad4E0[0xD24 - 0x4E0];
    f32 value;
} Obj;

/* Shows the remaining time of the round in seconds with two digits in the middle; 99 if the time is not limited. */
void ApeFistGameMain_showTime(Obj *o) {
    f32 v = o->value;
    s32 n = v;

    if (v != -1.0f) {
        v = n / 10;
        o->tens = v;
        o->ones = n % 10;
    } else {
        o->ones = 9.0f;
        o->tens = 9.0f;
    }
}
