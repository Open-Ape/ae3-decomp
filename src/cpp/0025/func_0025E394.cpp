// Collects five tagged names from a field list. The first two are required; the rest get defaults.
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

struct Key {
    s128 low, high;
};
struct Field { s128 tag, low, high; };
struct Header { u8 pad[0x18]; s32 count; };
struct Result { Key field[5]; };

extern "C" {
extern s8 D_0073F760;
extern s128 D_0073F770[5];
extern const s128 D_006EBDC0, D_006EBDD0, D_006EBDE0, D_006EBDF0, D_006EBE00;
extern const Key D_006EBE10;
extern const char D_006EBE30[];
Key Octaword_fromText(const char *) throw();

bool func_0025E394(Result *out, const Header *header, const Field *fields)
{
    if (!D_0073F760) {
        D_0073F770[0] = D_006EBDC0;
        D_0073F770[1] = D_006EBDD0;
        D_0073F770[2] = D_006EBDE0;
        D_0073F770[3] = D_006EBDF0;
        D_0073F770[4] = D_006EBE00;
        /* matching device: volatile keeps the guard store after the table stores. */
        *(volatile s8 *)&D_0073F760 = 1;
    }
    s32 seen = 0;
    for (s32 i = 0; i < header->count; ++i) {
        for (s32 j = 0; j < 5; ++j) {
            if (equalHalf(D_0073F770[j], fields[i].tag)) {
                s32 bit = 1 << j;
                if (seen & bit)
                    continue;
                seen |= bit;
                switch (j) {
                case 0:
                    out->field[0].low = fields[i].low;
                    out->field[0].high = fields[i].high;
                    break;
                case 1:
                    out->field[1].low = fields[i].low;
                    out->field[1].high = fields[i].high;
                    break;
                case 2:
                    out->field[2].low = fields[i].low;
                    out->field[2].high = fields[i].high;
                    break;
                case 3:
                    out->field[3].low = fields[i].low;
                    out->field[3].high = fields[i].high;
                    break;
                case 4:
                    out->field[4].low = fields[i].low;
                    out->field[4].high = fields[i].high;
                    break;
                }
                break;
            }
        }
    }
    if (!(seen & 4)) {
        /* matching device: copy through a local key. */
        Key key;
        key = D_006EBE10;
        out->field[2] = key;
    }
    if (!(seen & 8)) {
        out->field[3] = Octaword_fromText(0);
    }
    if (!(seen & 16)) {
        out->field[4] = Octaword_fromText(D_006EBE30);
    }
    return (seen & 3) == 3;
}
}
