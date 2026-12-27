/* matching device: -fno-builtin keeps the eight-byte memcpy call. */
#include "common.h"
s32 ApeThrowRanking_findPlace(u8 *, f32);
void *memcpy(void *, const void *, u32);

/* Enters a throw and its team in the ranking and marks the place as new, if the distance is good enough; called after
 * each valid throw. */
void ApeThrowRanking_insert(u8 *self, s32 a, s32 b, f32 value)
{
    s32 pos = ApeThrowRanking_findPlace(self, value);
    if (pos >= 0) {
        s32 i = 3;
        if (pos <= i) {
            u8 *dst = self + 0x2C;
            u8 *src = self + 0x24;
            do {
                u8 *p;
                memcpy(dst, src, 8);
                dst -= 8;
                src -= 8;
                p = (u8 *)(i + (s32)self);

                p[5] = p[4];
                i--;
            } while (i >= pos);
        }
        {
            u8 *q = self + pos * 8;
            *(s16 *)(q + 0x12) = b;
            self[pos + 4] = 1;
            *(f32 *)(q + 0xC) = value;
            *(s16 *)(q + 0x10) = a;
            /* matching device: keep this halfword store last. */
            asm volatile("" : : "m"(*(s16 *)(q + 0x10)));
        }
    }
}
