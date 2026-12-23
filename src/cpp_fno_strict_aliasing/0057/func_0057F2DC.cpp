/* matching device: -fno-strict-aliasing orders the guard and member stores */
#include "mpeg2_stream.h"

extern "C" {
void func_0031A240(Mpeg2Stream *, s32);
void func_0031A3C8();
}

/* Moves the movie on to the given time. */
extern "C" void func_0057F2DC(s32, s32 time)
{
    func_0031A240(&getMovie<func_0031A3C8>(), time);
}
