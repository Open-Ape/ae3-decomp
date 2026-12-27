#include "common.h"
#include "placeholder.h"

/* Moves the point that the radar gets from a monkey behind its back; used for hanging monkeys with a special option. */
extern "C" void monkeyBody_setRadarPointBehind(void* arg0, s32 arg1)
{
    FIELD(FIELD(arg0, void*, 0x0), u8, 0xC5) = arg1;
}
