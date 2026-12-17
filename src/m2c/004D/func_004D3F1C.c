#include "common.h"
#include "m2c_macros.h"

void func_004D4EA0(void *);
extern f32 D_00635488;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
void func_004D3F1C(void *arg0) {
    f32 time;
    s32 i;
    s32 triggered;
    u8 *entry;

    triggered = 0;
    if (M2C_FIELD(arg0, s32 *, 0x64) == 0) {
        if (M2C_FIELD(arg0, s32 *, 0x6C) >= 5) {
            M2C_FIELD(arg0, s32 *, 0x64) = 1;
            triggered = 1;
        }
    }
    time = EE_fmaxx((f32)(M2C_FIELD(arg0, f32 *, 0x68) - D_00635488), 0.0f);
    M2C_FIELD(arg0, f32 *, 0x68) = time;
    if (time <= 0.0f) {
        M2C_FIELD(arg0, s32 *, 0x64) = 0;
        M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    }
    if (triggered != 0) {
        i = 0;
        if (M2C_FIELD(arg0, s32 *, 0x7C) > 0) {
            do {
                entry =
                    M2C_FIELD(arg0, u8 **, 0x74) + (*(s16 *)((i * 2) + M2C_FIELD(arg0, s32 *, 0x78)) * 0x180);

                i++;
                s32 valid = (u32)(M2C_FIELD(entry, s32 *, 0x2C) - 10) < 2U;

                if ((u8)valid) {
                    func_004D4EA0(entry);
                }
                /* matching device: reload the count after each callback. */
            } while (i < M2C_FIELD(arg0, volatile s32 *, 0x7C));
        }
    }
}
