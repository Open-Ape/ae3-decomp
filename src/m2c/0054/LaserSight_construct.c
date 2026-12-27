#include "common.h"
#include "m2c_macros.h"
f32 Random_nextFloat();
extern s32 gameRandom;

/* Fills a new laser line with its points, colours, number of sections and width, and starts the pattern at random
 * places. */
void LaserSight_construct(void *arg0, s128 arg1, s128 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0)
{
    s32 var_t6;

    var_t6 = 1;
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s128 *, 0) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0x30) = arg3;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32)arg4;
    M2C_FIELD(arg0, f32 *, 0x38) = fparg0;
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32)arg5;
    M2C_FIELD(arg0, f32 *, 0x20) = Random_nextFloat(&gameRandom);
    M2C_FIELD(arg0, f32 *, 0x24) = Random_nextFloat(&gameRandom);
    M2C_FIELD(arg0, f32 *, 0x28) = Random_nextFloat(&gameRandom);
    M2C_FIELD(arg0, f32 *, 0x2C) = Random_nextFloat(&gameRandom);
}
