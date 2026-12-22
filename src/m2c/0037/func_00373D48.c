#include "common.h"

_Bool func_001DA880(void *, s32, u8, s32);
#ifdef VERSION_SCPS_15096
s32 func_001DAC20(void *, s32, s8 *, s32, s32, s32);
#else
s32 func_001DAC20(void *, s32, s8 *, s32, s32, s32, u8);
#endif
s32 func_0036EDAC(s32, void *, void *);
void func_0036EDE8(void *);
void func_0049A688(void *);
extern char D_00717BD0[], D_00717BF0[];
extern s8 D_00717BF8[];
extern s8 D_0072C7A0;
extern u8 D_00771798[];

/* Compare a single read with two adjacent reads of the same file.
 * The original stops in the loop on the first byte that differs. */
void func_00373D48(void)
{
    s32 handle, i;
    s8 *first;
    s8 *second;

    if (!D_0072C7A0) {
        func_0049A688(D_00771798);
        D_0072C7A0 = 1;
    }

    u8 *dev = D_00771798;
    first = (s8 *)func_0036EDAC(0x200000, D_00717BF0, D_00717BD0);
    second = (s8 *)func_0036EDAC(0x200000, D_00717BF0, D_00717BD0);

    s8 *file = D_00717BF8;
#ifdef VERSION_SCPS_15096
    func_001DAC20(dev, (s32)&handle, file, (s32)first, 0, 0x200000);
#else
    func_001DAC20(dev, (s32)&handle, file, (s32)first, 0, 0x200000, 0);
#endif
    s32 chunk = 0xFEE40;
    func_001DA880(dev, handle, 1, 0);
#ifdef VERSION_SCPS_15096
    func_001DAC20(dev, (s32)&handle, file, (s32)second, 0, chunk);
#else
    func_001DAC20(dev, (s32)&handle, file, (s32)second, 0, chunk, 0);
#endif
    func_001DA880(dev, handle, 1, 0);
#ifdef VERSION_SCPS_15096
    func_001DAC20(dev, (s32)&handle, file, (s32)(second + chunk), chunk, 0x1011C0);
#else
    func_001DAC20(dev, (s32)&handle, file, (s32)(second + chunk), chunk, 0x1011C0, 0);
#endif
    func_001DA880(dev, handle, 1, 0);

    for (i = 0; i < 0x200000; ++i) {
        if (first[i] != second[i])
            for (;;) {}
    }
    func_0036EDE8(first);
    func_0036EDE8(second);
}
