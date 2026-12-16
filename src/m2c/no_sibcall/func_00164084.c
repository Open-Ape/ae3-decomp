/* matching device: -fno-optimize-sibling-calls preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
f32 func_00163C88(void *);                          /* extern */
void func_001641A0(void *);                      /* extern */
f32 func_001642B0(void *);                          /* extern */
/* The caller sets f12 before the conditional call. */
void func_001643F4(void *, f32);                 /* extern */
void func_00164608(void *);                            /* extern */
void func_0049E830(s32, f32);                    /* extern */
extern u8 D_0063D576;

void func_00164084(void *self, f32 scale) {
    f32 delta;
    f32 override;
    f32 limit;
    s32 counter;
    s32 remaining;
    s32 hasLimit;
    u8 mode;

    if ((M2C_FIELD(self, u8 *, 0xB1) != 0) || (D_0063D576 == 0)) {
        mode = M2C_FIELD(self, u8 *, 0xB0);
        if ((mode != 0) && (mode != 2)) {
            counter = M2C_FIELD(self, s32 *, 0x134);
            /* matching device: preserve the pre-increment value. */
            s32 old = counter;
            asm("" : "+r"(counter) : "r"(old));
            M2C_FIELD(self, s32 *, 0x134) = (s32) (counter + 1);
            if (old > 0) {
                remaining = M2C_FIELD(self, s32 *, 0xB4) - 1;
                M2C_FIELD(self, s32 *, 0xB4) = remaining;
                if (remaining <= 0) {
                    func_00164608(self);
                    delta = func_001642B0(self) * scale;
                    hasLimit = 1;
                    override = M2C_FIELD(self, f32 *, 0x138);
                    M2C_FIELD(self, f32 *, 0xC0) = (f32) (M2C_FIELD(self, f32 *, 0xC0) + delta);
                    M2C_FIELD(self, f32 *, 0xC4) = (f32) (M2C_FIELD(self, f32 *, 0xC4) + delta);
                    if (!(override >= 0.0f)) {
                        hasLimit = 0;
                    }
                    limit = override;
                    if (!(hasLimit & 0xFF)) {
                        limit = func_00163C88(self);
                    }
                    /* matching device: stage the float in the call argument register. */
                    register f32 arg asm("$f12") = delta;
                    if (M2C_FIELD(self, f32 *, 0xC0) < limit) {
                        func_001643F4(self, arg);
                        arg = delta;
                    }
                    func_0049E830(M2C_FIELD(self, s32 *, 0x120), arg);
                    if (limit <= M2C_FIELD(self, f32 *, 0xC0)) {
                        func_001641A0(self);
                    }
                }
            }
        }
    }
}
