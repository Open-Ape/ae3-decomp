#include "common.h"
#include "m2c_ee_packed.h"

static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inv = ~(u64)packed;
    s32 same;
    /* matching device: test all four packed comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv));
    return same;
}

/* The 48-byte stride and the two tag handlers suggest this layout. */
struct Field { s128 tag, lo, hi; };
struct Header { u8 pad[0x18]; s32 count; };
struct Result { s128 lo, hi; f32 value; };

extern "C" {
extern s8 D_0073F730;
extern s128 D_0073F740[2];
extern const s128 D_006EBD90, D_006EBDA0;
f32 atoff(const char *);

u8 func_0025E238(Result *out, const Header *header, const Field *fields)
{
    if (!D_0073F730) {
        D_0073F740[0] = D_006EBD90;
        D_0073F740[1] = D_006EBDA0;
        D_0073F730 = 1;
    }
    s32 seen = 0;
    for (s32 i = 0; i < header->count; ++i) {
        for (s32 j = 0; j < 2; ++j) {
            if (equalHalf(D_0073F740[j], fields[i].tag)) {
                s32 bit = 1 << j;
                if (seen & bit)
                    continue;
                seen |= bit;
                switch (j) {
                case 0:
                    out->lo = fields[i].lo;
                    out->hi = fields[i].hi;
                    break;
                case 1:
                    out->value = atoff((const char *)&fields[i].lo);
                    break;
                }
                break;
            }
        }
    }
    if (!(seen & 2))
        out->value = 1.0f;
    return seen & 1;
}
}
