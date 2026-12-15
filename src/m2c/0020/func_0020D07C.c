#include "common.h"

typedef struct { s32 h0; s32 h4; s32 h8; } R;
extern f32 D_00635484;
R *func_0016533C(s32);

/* matching device: pmaxw clamp as asm (the compiler does not emit pmaxw for a scalar max) */
static inline u128 MaxW(s32 a, s32 b) { u128 r; __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); return r; }
static inline s32 LowW(u128 v) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(v)); return r; }

void func_0020D07C(s32 a, s32 b, f32 t) {
    R *r = func_0016533C(b);
    r->h8 = a;
    if (t <= 0.0f) {
        r->h4 = 0;
        r->h0 = -1;
    } else {
        r->h4 = 0;
        r->h0 = LowW(MaxW((s32)(t * D_00635484), 1));
    }
}
