#include "common.h"

s32 func_00284178(void);
void func_004DCAD8(void *, s32);
extern f32 D_00635488;

/* matching device: use the EE max.s instruction for the lower clamp. */
static inline f32 EE_max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

/* matching device: use the EE min.s instruction for the upper clamp. */
static inline f32 EE_min(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

typedef struct { f32 value; s32 state; f32 time; } Fade;

void func_004DBEFC(Fade *p)
{
    f32 dt = D_00635488;
    p->time += dt;
    if (func_00284178()) return;
    if (p->value > 0.0f) func_004DCAD8(p, (s32)(p->value * 127.0f));
    s32 mode = p->state;
    switch (mode) {
    case 0:
        p->value = EE_max(0.0f, p->value - 2.0f * D_00635488);
        break;
    case 1:
        p->value = EE_min(1.0f, p->value + 2.0f * D_00635488);
        break;
    }
}
