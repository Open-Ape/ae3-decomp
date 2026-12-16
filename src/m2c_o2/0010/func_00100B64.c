#include "common.h"

typedef struct { u8 pad[0x14]; s32 h14; s32 h18; } S;

s32 func_00100B64(S *p, s32 k, s32 off) {
    u16 key = k;
    u8 *e = (u8 *)p + p->h18 + k;
    u8 *base = (u8 *)p + p->h14;
    if (off == 0) {
        u16 n = *(u16 *)(e + 6);
        if (n == 0) {
            return -1;
        }
        off = n * 4;
    } else {
        off += *(u16 *)(base + off);
    }
    /* matching device: retain the original base through the address calculation. */
    u8 *lookup = base + off;
    __asm__("" : "+r"(lookup) : "r"(base));
    return *(u16 *)(lookup + 2) == key ? off : -1;
}
