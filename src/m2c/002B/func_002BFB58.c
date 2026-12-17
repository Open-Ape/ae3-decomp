#include "common.h"

void *_Znwj(unsigned);
s32 *func_0028A31C(void);
s32 func_0028A508(s32 *, const char *);
void func_00544A1C(void *, s128, s128, s32, s32, s32, f32);
extern const char *D_006939B0[];
extern s32 D_007406F8[];

void *func_002BFB58(s128 a, s128 b, s32 x, s32 y, s32 z, f32 scale)
{
    s32 savedY = y;
    /* matching device: hold the full-width fifth argument in s6 across the lookup loop. */
    register s32 savedZ asm("s6") = z;

    s32 i = 0;
    s32 *manager = func_0028A31C();
    void *object;
    /* matching device: keep the loop index live across the manager lookup. */
    asm volatile("" : : "r"(i));
    do {
        s32 index = i++;
        D_007406F8[index] = func_0028A508(manager, D_006939B0[index]);
    } while (i < 5);
    object = _Znwj(0x40);
    func_00544A1C(object, a, b, x, savedY, savedZ, scale);
    return object;
}
