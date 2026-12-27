#include "common.h"
#include "m2c_ee_packed.h"

typedef struct { s128 a, b; } Name;

static inline f32 Low(s128 v)
{
    f32 x;
    /* matching device: read the low vector word */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Takes two numbers of frames from a command, how long a blinking fragment is visible and how long it is hidden. */
void BreakableFragment_CommandListener_onCommand(s32 *out, const Name *name, s128 pair)
{
    Name copy = *name;
    s32 x = (s32)Low(pair);
    s32 y = (s32)Low(m2c_ee_prot3w(pair));
    out[1] = x;
    out[2] = y;
    out[3] = x + y;
}
