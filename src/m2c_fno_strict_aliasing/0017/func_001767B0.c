#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct { s128 lo, hi; } Name;
extern Name D_006CE7A0;
extern const char *D_006A663C;
s32 strncmp(const char *, const char *, u32);
s32 func_0018B5E8(void *, s32);
s32 func_0017C39C(void *, s32);

/* matching device: -fno-strict-aliasing preserves the order of the name copy and data loads. */
s32 func_001767B0(u8 *self, void *arg)
{
    Name key;
    s32 same;
    void **object = M2C_FIELD(self, void ***, 0x4C0);
    s32 (*call)(void **) = M2C_FIELD(*object, s32 (**)(void **), 8);

    /* matching device: reload the receiver after the virtual slot lookup. */
    __asm__ volatile("" ::: "memory");
    if (call(M2C_FIELD(self, void ***, 0x4C0)) == 1) {
        u8 *data = M2C_FIELD(M2C_FIELD(self, void **, 8), u8 **, 16);
        same = 0;
        key = D_006CE7A0;
        if (EQ128(M2C_FIELD(data, s128 *, 32), key.lo))
            same = EQ128(M2C_FIELD(data, s128 *, 48), key.hi) != 0;
        if ((u8)same)
            return 0;
    }
    if (strncmp(M2C_FIELD(M2C_FIELD(self, void **, 8), char **, 16) + 256, D_006A663C, 3)) {
        M2C_FIELD(self, s32 *, 0x43C) = 0;
        func_0018B5E8(self + 0x4D4, 1);
    }
    func_0017C39C(arg, 18);
    return 0;
}
