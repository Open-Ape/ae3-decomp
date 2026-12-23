/* matching device: -fno-sched-interblock preserves the instruction order. */
#include "common.h"

struct Name { u128 a, b; };
extern "C" Name Octaword_fromText(const char *);

extern "C" s32 func_00274A08(Name *out, const u8 *src)
{
    s8 buf[32];
    s8 *dst = buf;
    buf[31] = 0;
    for (;;) {
        u8 c = *src;
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        if ((s8)c != ':') {
            *dst++ = c;
            if (buf[31] != 0)
                return 0;
            /* matching device: constrain the lifetime of src. */
            __asm__("" : "+r"(src));
            ++src;
        } else {
            *dst = 0;
            *out = Octaword_fromText((const char *)buf);
            return 1;
        }
    }
}
