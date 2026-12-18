#include "common.h"

extern u8 D_00649910[];
extern const char D_006EF918[];
s32 func_00236508(void);
s32 func_002369B4(void);
_Bool func_002374E8(const char *);

void func_00291738(u8 *out)
{
    u8 *base = D_00649910;
    u8 *flag = out + 2;
    s32 enabled = 0;
    /* matching device: keep the word load before narrowing the byte. */
    out[0] = *(volatile s32 *)(base + 4);
    *(s16 *)(out + 4) = (s32)*(f32 *)(base + 8);
    *(f32 *)(out + 12) = *(f32 *)(base + 16);
    /* matching device: keep the word load before narrowing to a halfword. */
    *(s16 *)(out + 6) = *(volatile s32 *)(base + 196);
    *(s16 *)(out + 16) = (s32)*(f32 *)(base + 20);
    out[20] = (s32)(*(f32 *)(base + 24) * 0.01f);
    out[1] = func_00236508();
    if (func_002369B4() || func_002374E8(D_006EF918))
        enabled = 1;
    *flag = enabled;
}
