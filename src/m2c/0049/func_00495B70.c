#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
s32 func_001058B4(s32);
s32 func_00106610(s32, s32, f32);
/* The subtraction after the call uses its signed result. */
s32 func_00106668(s128, s128, s32);
s128 func_00108830(void);

void func_00495B70(void *self)
{
    s32 index;
    s32 offset;

    offset = 2 - func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0);
    index = func_001058B4(func_00106610(0, 3, M2C_FIELD(self, f32 *, 0x2674) /
                                             M2C_FIELD(self, f32 *, 0x267C)) * 3 + offset);
    /* The six entries are copied to the stack before indexing, as in func_00494A6C. */
    s32 choices[] = {5, 6, 7, 2, 3, 4};
    func_001043E8(self, choices[index], 1);
    M2C_FIELD(self, _Bool *, 0x7B) = 1;
    if (M2C_FIELD(self, f32 *, 0x14C) >= M2C_FIELD(self, f32 *, 0x1A8)) {
        func_001043E8(self, 7, 1);
    }
}
