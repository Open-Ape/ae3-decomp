#include "m2c_ee_packed.h"
#include "m2c_macros.h"

void func_003794F8(s128 pos, s128 color, f32 size);
s32 isDebugDisplayOn(void);

/* matching device: -fno-schedule-insns keeps the color pairs in order.
 * -fno-optimize-sibling-calls preserves the return after the third box. */
void HangerEntity_draw(void *self)
{
    s128 second;
    s128 last;

    if (isDebugDisplayOn() != 0) {
        /* matching device: pack the scalar bits for the blue and alpha lanes. */
        s128 high = m2c_ee_ppacw_bits(0x3F800000, 0x3F800000);
        /* matching device: build the red and green pair in t7 before copying it
         * to s3. Keep the size ready for the first call during both packs. */
        register s128 low asm("t7");
        s128 color;
        __asm__("ppacw %0,%2,%3\n\tppacw %1,%4,%0"
                : "=&r"(low), "=r"(color)
                : "r"(0), "r"(0x3F800000), "r"(high), "f"(2.0f));
        register s128 saved asm("s3") = low;
        func_003794F8(M2C_FIELD(self, s128 *, 0x180), color, 2.0f);

        second = m2c_ee_ppacw_bits(high, m2c_ee_ppacw_bits(0, 0));
        func_003794F8(M2C_FIELD(self, s128 *, 0x190), second, 2.0f);

        last = second;
        if (M2C_FIELD(self, u8 *, 0x1A4) != 0) {
            last = m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(0x3F800000, 0), saved);
        }
        func_003794F8(M2C_FIELD(self, s128 *, 0x30), last, 3.0f);
    }
}
