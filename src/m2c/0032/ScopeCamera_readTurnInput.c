#include "common.h"
#include "game/movies/ScopeCamera.h"

typedef struct Limits {
    u8 on;
    f32 yawMin;
    f32 yawMax;
    f32 pitchMin;
    f32 pitchMax;
} Limits;

extern s32 PlayerCameraBase_turnByPad(ScopeCamera *, Limits *);

/* Reads buttons and the left stick to turn the scope, limiting pitch to 60 degrees either way and releasing automatic
 * aim at the RC car. */
void ScopeCamera_readTurnInput(ScopeCamera *o)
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
    if (PlayerCameraBase_turnByPad(o, &l))
        o->released = 1;
}
