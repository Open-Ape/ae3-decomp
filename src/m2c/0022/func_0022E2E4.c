#include "common.h"

extern s32 D_00647CA8;
extern f32 D_00635484;

/* the game clamps with pminw and takes the low word with sll (one-instruction helpers) */
static inline u128 MinW(s32 a, s32 b) { u128 r; __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 LowW(u128 v) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

s32 func_0022E2E4(void) {
    return LowW(MinW((f32)(D_00647CA8 * 100) / D_00635484, 0x57E3F));
}
