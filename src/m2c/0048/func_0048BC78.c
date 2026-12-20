#include "common.h"

/* The thresholds are selected from the ratio at 0x2390. */
typedef struct {
    u8 pad[0xF0];
    u128 position;
    u8 gap[0x34];
    f32 distance;
    u8 rest[0x2258];
    f32 current, unknown, maximum;
} Object;

u128 func_00108830(void);
/* The caller negates the integer result immediately after the call. */
s32 func_00106668(u128, u128, s32);
s32 func_001058B4(s32);
void func_001043E8(Object *, s32, s32);

void func_0048BC78(Object *p)
{
    f32 ratio = p->current / p->maximum;
    f32 limit = 30.0f;
    if (!(ratio >= 0.5f)) {
        limit = 20.0f;
        if (!(ratio >= 0.25f))
            limit = 10.0f;
    }
    if (limit < p->distance) {
        func_001043E8(p, 14, 1);
        return;
    }

    s32 diff = -func_00106668(p->position, func_00108830(), 0);
    /* matching device: keep the negation separate from the add in the call delay slot. */
    asm("" : "+r"(diff));
    s32 next = func_001058B4(diff + 2);
    switch (next) {
    case 0:
        func_001043E8(p, 3, 1);
        break;
    case 1:
        func_001043E8(p, 14, 1);
        break;
    case 2:
        func_001043E8(p, 4, 1);
        break;
    }
}
