/* matching device: limit the scheduler queue to four entries for the name loads. */
#include "common.h"
#include "mmi.h"

typedef struct { s128 lo, hi; } Name;

typedef struct { u8 changed; f32 left, right, low, high; } Range;
extern "C" {
int func_0020BA94(void);
u8 func_00292DDC(void);
int *func_00221728(void);
s32 func_0031D0E4(void *, Range *);
void func_0031CFA0(void *, bool);

void func_0031E250(void *self)
{
    f32 limit = 1.5707961f;
    f32 low = -0.95993096f;

    u8 *obj = (u8 *)func_0020BA94();
    if (obj == self && !func_00292DDC()) {
        Range range;
        Name *other = (Name *)func_00221728();

        /* matching device: keep the flag in t4 through the name comparison. */
        register s32 changed asm("t4") = 0;
        /* matching device: retain the flag register. */
        __asm__("" : "+r"(changed));
        s32 same = 0;
        /* matching device: use the EE packed comparison for both halves of the name. */
        if (EQ128(*(s128 *)(obj + 0x10), other->lo))
            same = EQ128(*(s128 *)(obj + 0x20), other->hi) != 0;
        if ((same ^ 1) != 0) {
            changed = 1;
            low = -0.3490658f;
        }
        range.changed = changed;
        range.left = limit;
        range.right = limit;
        range.low = low;
        range.high = 1.2217302f;
        if (func_0031D0E4(obj, &range))
            func_0031CFA0(obj, 1);
    }
}
}
