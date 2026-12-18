#include "common.h"
#include "m2c_macros.h"

void func_004D4EA0(void *);
extern f32 D_00635488;

/* matching device: clamp the timer with the EE max.s instruction. */
static inline f32 EE_fmaxx(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* The adjacent timer at 0x64 uses the same index array and 0x180-byte records. */
void func_004D3E04(void *self)
{
    f32 time;
    s32 i;
    s32 triggered;
    u8 *entry;

    triggered = 0;
    switch (M2C_FIELD(self, s32 *, 0x58)) {
    case 0:
        if (M2C_FIELD(self, s32 *, 0x60) >= 5) {
            M2C_FIELD(self, s32 *, 0x58) = 1;
            triggered = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(self, s32 *, 0x60) >= 10) {
            triggered = 1;
            M2C_FIELD(self, s32 *, 0x58) = 2;
        }
        break;
    /* matching device: keep the terminal state in the switch dispatch. */
    case 2:
        break;
    }

    time = EE_fmaxx(M2C_FIELD(self, f32 *, 0x5C) - D_00635488, 0.0f);
    M2C_FIELD(self, f32 *, 0x5C) = time;
    if (time <= 0.0f) {
        if (M2C_FIELD(self, s32 *, 0x58))
            M2C_FIELD(self, s32 *, 0x58) = 0;
        M2C_FIELD(self, s32 *, 0x60) = 0;
    }

    if (triggered) {
        i = 0;
        if (M2C_FIELD(self, s32 *, 0x7C) > 0) {
            do {
                s16 index = M2C_FIELD(self, s16 **, 0x78)[i];
                entry = M2C_FIELD(self, u8 **, 0x74) + index * 0x180;
                i++;
                s32 valid = M2C_FIELD(entry, u32 *, 0x2C) < 3U;
                if ((u8)valid)
                    func_004D4EA0(entry);
            } while (i < M2C_FIELD(self, s32 *, 0x7C));
        }
    }
}
