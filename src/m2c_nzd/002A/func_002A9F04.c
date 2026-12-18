/* matching device: -mno-check-zero-division omits the check on the positive divisor. */
#include "common.h"
#include "m2c_macros.h"

/* The halfword pair and float are inferred from the getter's result. */
typedef struct {
    u8 pad[2];
    u8 enabled;
    u8 pad3[9];
    f32 value;
    u16 count;
    u16 interval;
} Record;

Record *func_0029157C(void);
extern u8 D_00649910[];

void func_002A9F04(void *self)
{
    Record *record = func_0029157C();
    u8 *base = D_00649910;
    if (record->enabled && M2C_FIELD(base, s32 *, 0xC)) {
        void *layout = *M2C_FIELD(self, void ***, 0x58);
        M2C_FIELD(self, f32 *, 0x288) = M2C_FIELD(layout, f32 *, 8) - 1.0f;
    }
    M2C_FIELD(self, s32 *, 0x98) = 0;
    f32 count = (f32)record->count;
    M2C_FIELD(self, f32 *, 0x234) = count;
    s32 divisor = record->interval + 1;
    /* matching device: keep the returned record separate from the status base. */
    asm("" : "+r"(record) : "r"(base));
    /* matching device: reuse the base register for the second status read. */
    register s32 active asm("t5") = M2C_FIELD(base, s32 *, 0xC);
    s32 step = (s32)count / divisor;
    M2C_FIELD(self, s32 *, 0x244) = step;
    M2C_FIELD(self, s32 *, 0x22C) = step;
    if (active) {
        M2C_FIELD(self, f32 *, 0xE4) = 1.0f;
        M2C_FIELD(self, s8 *, 0xD9) = 0;
        /* matching device: keep the second float store after the byte clear. */
        asm volatile("" ::: "memory");
        M2C_FIELD(self, f32 *, 0xD0) = 1.0f;
    } else {
        M2C_FIELD(self, f32 *, 0xD0) = 0.0f;
        M2C_FIELD(self, s8 *, 0xD9) = 1;
        M2C_FIELD(self, f32 *, 0xE4) = 0.0f;
    }
    M2C_FIELD(self, s32 *, 0xE8) = 0;
    M2C_FIELD(self, s8 *, 0xD8) = 0;
    /* matching device: reload the record value after both clears. */
    asm volatile("" ::: "memory");
    M2C_FIELD(self, f32 *, 0x238) = record->value;
}
