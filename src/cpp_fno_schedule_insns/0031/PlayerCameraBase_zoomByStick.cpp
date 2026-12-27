/* matching device: -Os -G0 -fno-schedule-insns for the instruction schedule. */
#include "common.h"

extern "C" f32 game_pictureTime;
extern "C" f32 D_00697050;
extern "C" s128 D_006497C0;
extern "C" f32 D_006E0328;

/* Changes the scope or radar field of view with the right stick when zoom is enabled, clamping it between 20 degrees
 * and the default angle. */
extern "C" void PlayerCameraBase_zoomByStick(u8 *self)
{
    if (*(s32 *)(self + 0x2BC) & 0x200) {
        /* matching device: keep zero in f3 for the comparison and clears. */
        register f32 zero asm("$f3") = 0.0f;
        f32 scale = game_pictureTime;
        f32 rate = D_00697050;
        f32 mult = rate * scale;
        typedef long long Pair __attribute__((vector_size(16)));
        s128 hi = (s128)__builtin_mips5900_pcpyud((Pair)D_006497C0, (Pair)(s128)0);
        s32 word;
        /* matching device: extract the low word of the upper half. */
        asm("sll %0,%1,0" : "=r"(word) : "r"(hi));
        /* matching device: transfer the word to f1 as a float. */
        register f32 z asm("$f1");
        /* matching device: use a bit transfer without a numeric conversion. */
        asm("mtc1 %1,%0" : "=f"(z) : "r"(word));

        /* matching device: place the scaled delta in f4. */
        register f32 d asm("$f4") = z * mult;

        /* matching device: keep the input live through the product. */
        asm("" : "+f"(d) : "f"(z));
        if (d != zero) {
            /* matching device: reuse f1 for the upper bound. */
            register f32 ceiling asm("$f1") = D_006E0328;
            f32 v = *(f32 *)(self + 0x84) + d;
            *(f32 *)(self + 0x28C) = zero;
            *(f32 *)(self + 0x290) = zero;
            v = (v >? 20.0f) <? ceiling;
            v -= ceiling;
            *(f32 *)(self + 0x29C) = v;
            *(f32 *)(self + 0x298) = v;
            *(f32 *)(self + 0x2A0) = v;
        }
    }
}
