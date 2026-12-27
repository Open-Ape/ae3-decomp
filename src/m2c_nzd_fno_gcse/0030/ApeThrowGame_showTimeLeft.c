/* matching device: -mno-check-zero-division and -fno-gcse keep the digit divisions and reloads. */
#include "common.h"
#include "m2c_macros.h"
extern f32 D_00703924;
extern f32 D_00703928;
extern const f32 D_0070392C;

/* The four output slots hold decimal digits of the value in hundredths. */
void ApeThrowGame_showTimeLeft(u8 *self)
{
    /* matching device: preserve the alignment of the local buffer. */
    f32 digits[4] __attribute__((aligned(16)));
    /* matching device: keep the selected digit in f0 on both paths. */
    register f32 out asm("$f0");
    f32 *digit;
    f32 *marker;
    s32 hundredths;
    s32 lastThree;
    s32 lastTwo;
    s32 started;
    s32 digitOffset;
    s32 markerOffset;
    s32 index;
    u8 *slot;

    if (M2C_FIELD(self, f32 *, 0x1738) < 0.0f) {
        M2C_FIELD(self, f32 *, 0x1738) = 0.0f;
    }
    started = 0;
    index = 0;
    digitOffset = 0x24;
    digit = digits;
    markerOffset = 0x24;
    hundredths = (s32) (M2C_FIELD(self, f32 *, 0x1738) * 100.0f);
    lastThree = hundredths % 1000;
    lastTwo = lastThree % 100;
    digits[0] = (f32) (hundredths / 1000);
    digits[1] = (f32) (lastThree / 100);
    digits[2] = (f32) (lastTwo / 10);
    digits[3] = (f32) (lastTwo % 10);
    do {
        if (*digit == 0.0f && index <= 0 && !started) {
            if (M2C_FIELD(self, f32 *, 0x1738) < 3.0f) {
                marker = &D_00703924;
            } else {
                marker = &D_00703928;
            }
            *digit = *marker;
            slot = self + markerOffset;
            /* matching device: reload the digit after storing the leading marker. */
            out = *(volatile f32 *)digit;
        } else {
            /* matching device: compare f1 with f0 before reusing f0 for the digit. */
            register f32 value asm("$f1") = M2C_FIELD(self, f32 *, 0x1738);
            register f32 threshold asm("$f0") = 3.0f;
            if (value < threshold) {
                out = *digit;
                const f32 *bias = &D_0070392C;
                /* matching device: form the full bias address before the load. */
                asm("" : "+r"(bias));
                *digit = out + *bias;
                /* matching device: repeat the digit load only on the adjusted path. */
                out = *(volatile f32 *)digit;
            } else {
                out = *digit;
            }
            slot = self + digitOffset;
            started = 1;
        }
        M2C_FIELD(slot, f32 *, 0x4C0) = out;
        index += 1;
        digitOffset += 4;
        digit++;
        markerOffset += 4;
    } while (index < 4);
}
