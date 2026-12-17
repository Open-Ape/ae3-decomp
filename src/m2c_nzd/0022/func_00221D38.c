/* matching device: -Os -G0 -mno-check-zero-division omits redundant checks for constant divisors. */
#include "common.h"

typedef struct { s32 handle, pad, value; } Counter;
extern const char *D_00647C10[];
extern const char D_006E4EA0[];
void func_002A88C0(s32, const char *, s32);
void func_002A89A0(s32, const char *, f32);

void func_00221D38(Counter *counter)
{
    s32 digits[4];
    s32 i, visible = 0;
    s32 n = counter->value;
    digits[0] = n / 1000;
    digits[1] = n % 1000 / 100;
    digits[2] = n % 100 / 10;
    digits[3] = n % 10;
    for (i = 0; i < 4; i++) {
        /* matching device: preserve the digit loop scheduling boundary. */
        while (0) {}
        visible |= digits[i] > 0;
        func_002A88C0(counter->handle, D_00647C10[i], visible);
        func_002A89A0(counter->handle, D_00647C10[i], (f32)digits[i]);
    }
    if (counter->value == 0)
        func_002A88C0(counter->handle, D_006E4EA0, 0);
}
