/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

typedef struct { u8 pad[0x60]; float value; u8 first, second; } State;

int func_00373AE4(State **self)
{
    State *p = *self;
    /* matching device: keep n in $14 at initialization */
    register int n asm("$14") = (int)p->value;
    asm("" : "+r"(n));
    /* matching device: defer the addition until the second flag is tested */
    int result = 2 * n;
    if (!p->first) {
        if (p->second) {
            asm("" : "+r"(result));
            result += n;
        } else {
            result = n;
        }
    }
    return result;
}
