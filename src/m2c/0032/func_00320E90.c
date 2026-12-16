#include "common.h"

typedef struct Limits {
    u8 on;
    f32 yawMin;
    f32 yawMax;
    f32 pitchMin;
    f32 pitchMax;
} Limits;

typedef struct Obj {
    u8 pad[0x430];
    u8 limited;
} Obj;

extern s32 func_0031D0E4(Obj *, Limits *);

void func_00320E90(Obj *o)
{
    Limits l;

    {
        /* matching device: stage the value before its store. */
        __typeof__(l.on) value = 1;
        __asm__("" : "+r"(value));
        l.on = value;
    }
    l.yawMin = -1.57079613f;
    l.yawMax = 1.57079613f;
    l.pitchMin = -1.04719734f;
    l.pitchMax = 1.04719734f;
    if (func_0031D0E4(o, &l))
        o->limited = 1;
}
