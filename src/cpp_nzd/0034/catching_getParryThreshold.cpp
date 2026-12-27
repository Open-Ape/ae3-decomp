/* matching device: -mno-check-zero-division omits the trap for the fixed divisor. */
#include "common.h"

extern "C" s32 playerParry_getCount(void);
extern "C" s32 catching_countMonkeysLeft(void);
extern "C" s32 stage_isZeroA(void);
extern "C" s32 D_00697224;
extern "C" s8 D_00697C00[];
extern "C" s8 D_00697C18[][4];

/* Adjusts the monkey's parry threshold for a prone player, the parry count and the number of monkeys left, with an
 * upper limit of one. */
extern "C" f32 catching_getParryThreshold(u8 *self, f32 value)
{
    s32 index = playerParry_getCount();
    s32 mode = catching_countMonkeysLeft();
    if (self[0x850]) {
        f32 diff = value - 0.3f;
        /* matching device: clamp the difference with zero as the second operand. */
        asm("max.s %0,%1,%2" : "=f"(value) : "f"(diff), "f"(0.0f));
    }
    if (value > 0.0f && !stage_isZeroA()) {
        if (index >= 20)
            index %= 20;
        value += D_00697C00[index] * 0.01f;
        if (mode < 4) {
            s32 row = mode == 1 ? 0 : mode == 2 ? 1 : 2;
            value += D_00697C18[row][D_00697224] * 0.01f;
        }
    }
    /* matching device: keep the running sum in its register until the final clamp. */
    asm("" : "+f"(value));
    return value <? 1.0f;
}
