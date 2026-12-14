// Constructor that packs a string of 3-byte groups into an array of 24-bit colour words. Retail keeps both
// constructor copies: the base-object one (C2) at 0x00370678 and the complete-object one (C1) at 0x00370718.
#include "common.h"
typedef unsigned int size_t;

extern "C" {
extern s32 strlen(const char *);
}
void *operator new[](size_t);

struct B_00370678 {
    s32 count;
    u32 *data;
    B_00370678(const char *s);
};

B_00370678::B_00370678(const char *s)
{
    s32 i;
    u32 *d;
    const u8 *p = (const u8 *)s;

    count = strlen(s) / 3;
    d = new u32[count];
    data = d;
    for (i = 0; i < count; i++) {
        u32 g = p[i * 3 + 1] << 16;
        u32 b = p[i * 3 + 2] << 8;
        d[i] = (p[i * 3] << 24) + (b + g);
    }
}
