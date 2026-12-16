/* matching device: -fno-cse-skip-blocks for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { u8 pad[6]; s16 h6; } R;
typedef struct { u8 pad[4]; u8 b4; u8 pad2[0x33]; f32 f38; } S;
s32 func_0029157C(void);

/* matching device: packed maximum. */
static inline u128 MaxW(s32 a, s32 b) { u128 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
/* matching device: packed minimum. */
static inline u128 MinW(s32 a, s32 b) { u128 r; __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
/* matching device: extract the low lane. */
static inline s32 LowW(u128 v) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

void func_002ACBF0(S *p, s32 n) {
    R *r = (R *)func_0029157C();
    p->b4 = 0;
    {
        f32 *d = &p->f38;
        f32 f = 241.0f;
        if (n != 0) {
            f = 240.0f;
        }
        *d = f;
    }
    r->h6 = LowW(MinW(LowW(MaxW((u16)r->h6 + n, 0)), 9999));
}
