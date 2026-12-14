// Constructor of a text buffer that formats a 128-bit value as "[ xx xx ... ]" (16 hexadecimal bytes).
// Retail keeps both constructor copies: the base-object one (C2) at 0x003594C8 and the complete-object one (C1)
// at 0x00359540.
#include "common.h"
extern "C" int sprintf(char *, const char *, ...);

struct B_003594C8 {
    char text[0x40];
    B_003594C8(u128 value);
};

B_003594C8::B_003594C8(u128 value)
{
    char *out = text;
    union {
        u128 v;
        u8 b[16];
    } u;
    u.v = value;

    out += sprintf(out, "[ ");
    for (s32 i = 0; i < 16; i++)
        out += sprintf(out, "%02x ", u.b[i]);
    sprintf(out, "]");
}
