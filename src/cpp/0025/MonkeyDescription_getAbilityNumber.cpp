// Index of an attack name in the table of the player's attacks, or -1.
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* The packed comparison of two quadwords; its low 64 bits are all ones when every word is equal. */
static inline s128 compareWords(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    return (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
}

/* Test for the first quadword of a name. */
static inline s64 equalLow(s128 a, s128 b)
{
    u64 bits = compareWords(a, b);
    u64 rest;
    /* matching device: hide the inversion, so the test below stays a comparison with zero. */
    __asm__("nor %0,$0,%1" : "=r"(rest) : "r"(bits));
    s64 equal = 0;
    if (rest == 0) {
        equal = 1;
        bits = 0; /* matching device: a dead store delays the conversion of this branch into sltiu. */
    }
    return equal;
}

/* Test for the second quadword, and for both halves of the name searched for. */
static inline s32 equalHigh(s128 a, s128 b)
{
    u64 bits = compareWords(a, b);
    s32 equal;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(bits));
    return equal;
}

/* A name of up to 31 bytes, padded with zeros. */
struct Name {
    s128 lo, hi;
    bool isEmpty() const { return equalLow(lo, 0) && equalHigh(hi, 0); }
};

struct Attack {
    u8 pad[0x20];
    s128 lo, hi; /* name */
    bool isUnnamed() const { return equalHigh(lo, 0) && equalHigh(hi, 0); }
    bool hasName(const Name &n) const { return equalLow(lo, n.lo) && equalHigh(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *name, const char *text);
extern s8 D_0073F4E8;   /* set once the table is filled */
extern Name D_0073F4F0[18];
extern const char D_006EB958[]; /* scratch */
extern const char D_006EB968[]; /* stone */
extern const char D_006EB970[]; /* banana peel */
extern const char D_006EB988[]; /* punch */
extern const char D_006EB998[]; /* kick */
extern const char D_006EB9A8[]; /* spear */
extern const char D_006EB9B0[]; /* throwing star */
extern const char D_006EB9C0[]; /* machine gun */
extern const char D_006EB9D0[]; /* laser gun */
extern const char D_006EB9E8[]; /* bomb */
extern const char D_006EB9F8[]; /* pistol */
extern const char D_006EBA08[]; /* missile */
extern const char D_006EBA18[]; /* beam rifle */
extern const char D_006EBA30[]; /* heart beam */
extern const char D_006EBA48[]; /* fire breath */
extern const char D_006EBA58[]; /* sword */
extern const char D_006EBA60[]; /* spin attack */
}

extern "C" s32 MonkeyDescription_getAbilityNumber(const Attack *attack)
{
    if (!D_0073F4E8) {
        Name *table = D_0073F4F0;
        Octaword_fromText(&table[0], D_006EB958);
        Octaword_fromText(&table[1], D_006EB968);
        Octaword_fromText(&table[2], D_006EB970);
        Octaword_fromText(&table[3], D_006EB988);
        Octaword_fromText(&table[4], D_006EB998);
        Octaword_fromText(&table[5], D_006EB9A8);
        Octaword_fromText(&table[6], D_006EB9B0);
        Octaword_fromText(&table[7], D_006EB9C0);
        Octaword_fromText(&table[8], D_006EB9D0);
        Octaword_fromText(&table[9], D_006EB9E8);
        Octaword_fromText(&table[10], D_006EB9F8);
        Octaword_fromText(&table[11], D_006EBA08);
        Octaword_fromText(&table[12], D_006EBA18);
        Octaword_fromText(&table[13], D_006EBA30);
        Octaword_fromText(&table[14], D_006EBA48);
        Octaword_fromText(&table[15], D_006EBA58);
        Octaword_fromText(&table[16], D_006EBA60);
        table[17].lo = 0;
        table[17].hi = 0;
        D_0073F4E8 = 1;
    }

    bool found = attack->isUnnamed();
    s32 index = -1;
    s32 i = 0;
    while (!found && !D_0073F4F0[i].isEmpty()) {
        found = attack->hasName(D_0073F4F0[i]);
        s32 next = i + 1;
        index = i;
        i = next;
    }
    return found ? index : -1;
}
