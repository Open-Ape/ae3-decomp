#include "common.h"

s32 Sg2SepSetForceDsp(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0);

/* Starts a sound effect given by its bank and two numbers, and returns the handle of its sequence. */
s32 Sg2Sep_play(s32 a0, s32 a1, s32 a2, s32 a3)
{
    return Sg2SepSetForceDsp(a0, a1, a2, a3, 2);
}
