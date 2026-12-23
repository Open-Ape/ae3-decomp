#include "common.h"
#include "m2c_macros.h"

void func_00165578(void *, void *, s128);
void func_0020D244(s128, s128, f32, f32);
void Octaword_fromText(void *, const char *);
extern const char D_006C2D00[];

static inline s128 readVector(const s128 *p)
{
    return *p;
}

s32 boss_bossBase_006A54E8_onHit(void *self, s32 arg1, s32 arg2, const s128 *position)
{
    s128 *value;
    u8 buffer[0x50] __attribute__((aligned(16)));
    s32 status;
    s32 enabled;
    s32 result;
    void **target;

    /* matching device: retain the byte mask on the range test. */
    if (arg1) {
        enabled = M2C_FIELD(self, u32 *, 0x4C) < 2U;
        result = 0;
    } else {
        enabled = M2C_FIELD(self, u32 *, 0x4C) < 2U;
        result = 0;
    }
    if (enabled & 0xFF) {
        target = M2C_FIELD(self, void ***, 0x170);
        value = (s128 *)(self + 0x160);
        status = M2C_FIELD(*target, s32 (**)(void **, s32, s32), 0x18)(target, arg1, -1);
        if ((status ^ 1) == 0) {
            Octaword_fromText(buffer + 0x30, D_006C2D00);
            M2C_FIELD(buffer, s128 *, 0x10) = M2C_FIELD(buffer, volatile s128 *, 0x30); /* matching device: keep the first load separate. */
            M2C_FIELD(buffer, s128 *, 0x20) = M2C_FIELD(buffer, s128 *, 0x40);
            func_00165578(buffer, buffer + 0x10, *value);
            func_0020D244(M2C_FIELD(self, s128 *, 0xF0), readVector(position), 3.0f, 3.0f);
        }
        result = status;
    }
    return result;
}
