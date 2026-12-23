#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
char *strcpy(char *, const char *);
s32 func_00187E30(char *, char **, s32);
void func_00182D50(void *, s32);
}

/* Layouts inferred from the 32-byte commands and the nested record scan. */
struct Input {
    u8 pad[0x54];
    s32 count, unknown;
    char (*lines)[32];
};
struct Owner {
    u8 pad[0x870];
    Input **nodes;
    s32 count;
    u8 pad878[8];
    u8 path[0x70];
    u8 cursor[0xA21 - 0x8F0];
    bool flag;
};
extern "C" {
extern Name D_006D2330;
void func_00187B04(void *);
void func_00196BA4(void *);
}

extern "C" s32 func_00197D78(Owner *self, void *other)
{
    if (self->nodes) {
        for (s32 i = 0; i < self->count; ++i) {
            Input *node = self->nodes[i];
            for (s32 j = 0; j < node->count; ++j) {
                /* Assumes a terminated record with at most eight tokens.
                 * The parser receives 32 even though the frame reserves eight pointers. */
                char line[32];
                char *args[8];
                strcpy(line, node->lines[j]);
                if (func_00187E30(line, args, 32) > 0) {
                    Name key, expected;
                    Octaword_fromText(&key, args[0]);
                    expected = D_006D2330;
                    if (key == expected)
                        self->flag = true;
                }
            }
        }
        func_00187B04(self->path);
        func_00196BA4(self->cursor);
    }
    func_00182D50(other, 4);
    return 0;
}
