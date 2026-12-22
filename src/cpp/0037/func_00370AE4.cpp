#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Doubles __attribute__((vector_size(16)));

/* A name is stored as two quadwords, printed as eight hexadecimal words. */
struct Name { Words lo, hi; };

extern "C" {
s32 func_003709D4(u8 *, const u8 *) throw();
s32 func_00370A08(u8 *, u32) throw();
}

static inline u32 word0(Words v)
{
    u32 n;
    /* matching device: read the low lane of a packed value. */
    asm("sll %0,%1,0" : "=r"(n) : "r"(v));
    return n;
}
static inline u32 word1(Words v) { return word0((Words)__builtin_mips5900_prot3w(v)); }
static inline Words upper(Words v) { return (Words)__builtin_mips5900_pcpyud((Doubles)v, (Doubles)(s128)0); }
static inline u32 word2(Words v) { return word0(upper(v)); }
static inline u32 word3(Words v) { return word1(upper(v)); }

/* Writes a space and one word at `out`, or only counts the characters when `out` is null. */
#define PUT_WORD(value) \
    if (out) \
        *out++ = ' '; \
    size++; \
    n = func_00370A08(out, value); \
    if (out) \
        out += n; \
    size += n;

/* Writes the text, the two quadwords in hexadecimal and a line feed. Returns the length. */
extern "C" s32 func_00370AE4(u8 *out, const u8 *text, const Name *name)
{
    s32 n;
    s32 size = func_003709D4(out, text);
    if (out)
        out += size;
    for (s32 i = 0; i < 2; i++) {
        Words v = i == 0 ? name->lo : name->hi;
        PUT_WORD(word0(v))
        PUT_WORD(word1(v))
        PUT_WORD(word2(v))
        PUT_WORD(word3(v))
    }
    if (out)
        *out = '\n';
    return ++size;
}
