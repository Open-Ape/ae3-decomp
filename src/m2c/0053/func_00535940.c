#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZN4Tim211initialize2EiiPKc();
void func_0025D55C();
/* The caller passes the initialization name in a1. The lookup only uses the index. */
s32 func_002885D8();
void *func_002886C0();
u32 func_00288AB0();
void func_00288BD4();
void func_002B43A0();
void func_002B5588();
void func_00435D60();
extern M2C_UNK D_006F2DA0;
extern M2C_UNK D_006F2DB0;

void func_00535940(void *self, const char *name, s32 index)
{
    s32 remaining;
    u32 address;
    s32 invalid;
    void *active;
    void *entry;
    void *updated;
    u8 *created;
    if ((M2C_FIELD(self, u8 *, 0x140)) == 0)
    {
        M2C_FIELD(self, _Bool *, 0x19C) = 0;
        func_002B43A0(self, name, &D_006F2DA0, index);
        func_0025D55C(self + 0x78, 1, 1);
#ifdef VERSION_SCPS_15096
        _ZN4Tim211initialize2EiiPKc(self + 0x60, 0x120, 0x20, &D_006F2DB0);
#else
        _ZN4Tim211initialize2EiiPKc(self + 0x60, 0x120, 0x28, &D_006F2DB0);
#endif
        func_00435D60(0);
#ifdef VERSION_SCPS_15096
        remaining = 0x23FF;
#else
        remaining = 0x2CFF;
#endif
        address = (M2C_FIELD(self, u32 *, 0x60)) | 0x20000000;
        do
        {
            remaining -= 1;
            *((u32 *)address) = 0x8000FFFF;
            address += 4;
        }
        while (remaining >= 0);
        invalid = -1;

        M2C_FIELD(self, s32 *, 0x20) = 1;
        M2C_FIELD(self, s64 *, 0x50) |= 0xD;
        func_002B5588(self);
        created = func_002886C0(index);
        M2C_FIELD(self, void **, 0x184) = created;
        M2C_FIELD(created, s8 *, 0x85) = 5;
        M2C_FIELD(created, s32 *, 4) &= ~1;
        entry = M2C_FIELD(self, void **, 0x184);
        M2C_FIELD(entry, f32 *, 0x38) = 1.0f;
        M2C_FIELD(entry, f32 *, 0x40) = 1.0f;
        M2C_FIELD(entry, f32 *, 0x3C) = 0.75f;
        func_00288AB0(M2C_FIELD(self, void **, 0x184), func_002885D8(index, &D_006F2DB0), invalid, invalid);
        if ((M2C_FIELD(self, s32 *, 0x70)) != 0)
        {
            active = M2C_FIELD(self, void **, 0x184);
            M2C_FIELD(active, s32 *, 4) |= 1;
            func_00288BD4(active, 0, 1);
            updated = M2C_FIELD(self, void **, 0x184);
            M2C_FIELD(updated, f32 *, 0x10) = 0.1f;
#ifdef VERSION_SCPS_15096
            M2C_FIELD(updated, f32 *, 0x14) =
                (f32)(M2C_FIELD(self, s32 *, 0x144) - M2C_FIELD(self, s32 *, 0x148)) * 0.06f + 0.27f;
#else
            M2C_FIELD(updated, f32 *, 0x14) =
                (f32)(M2C_FIELD(self, s32 *, 0x144) - M2C_FIELD(self, s32 *, 0x148)) * 0.0605f + 0.27f;
#endif
        }
        M2C_FIELD(self, _Bool *, 0x140) = 1U;
        M2C_FIELD(self, s32 *, 0x74) = invalid;
        M2C_FIELD(self, s32 *, 0x144) = invalid;
        M2C_FIELD(self, s32 *, 0x148) = 0;
        M2C_FIELD(self, s32 *, 0x70) = 0;
        /* matching device: finish the counter clears before the last two IDs. */
        asm volatile("" : : "m"(M2C_FIELD(self, s32 *, 0x70)) : "memory");
        M2C_FIELD(self, s32 *, 0x18C) = invalid;
        M2C_FIELD(self, s32 *, 0x188) = invalid;
    }
}
