#include "common.h"
#include "m2c_macros.h"

u8 func_001DB31C(void *, void *, s32, void *, void *, u8);
void func_0035E75C(s32 *, s32 *, s32 *, s32 *);
void func_0049A688(void *);
extern s8 D_0072C7A0;
extern u8 D_00771798[];

/* The word at +0x34 selects one of the two pointers starting at +0x2C. */
void func_003194B4(u8 *self, s32 value)
{
    s32 slots[4];
    slots[2] = value;
    if (!D_0072C7A0) {
        func_0049A688(D_00771798);
        D_0072C7A0 = 1;
    }

    void *state = D_00771798;
    if (!slots[2])
        func_0035E75C(&slots[0], &slots[1], &slots[2], &slots[3]);

    s32 flags = M2C_FIELD(self, s32 *, 0x14);
    void *context = M2C_FIELD(self, void **, 0x5C);
    void *entry = (void *)slots[2];
    func_001DB31C(state, self + 0x10, flags, entry, context, 1);

    u8 *base = self + 0xC;
    s32 index = M2C_FIELD(self, s32 *, 0x34) ^ 1;
    M2C_FIELD(self, s32 *, 0x34) = index;
    func_001DB31C(state, base, M2C_FIELD(self, s32 *, 0x14),
                  M2C_FIELD(base + index * 4, void **, 0x20),
                  M2C_FIELD(self, void **, 0x54), 0);
}
