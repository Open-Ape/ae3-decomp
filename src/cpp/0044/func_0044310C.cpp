// func_0044310C: for a name that fits the pattern D_006B8D60 and has no entry yet, fills a parameter block with the
// names of its parts and registers it.
#include "common.h"

/* matching device: compare each byte directly against the zero register. */
static inline u128 zeroBytes(u128 v)
{
    u128 r;
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* True when all four words of a comparison are set. */
static inline s32 all(u128 mask)
{
    s32 result;
    /* matching device: reduce the inverted halfword mask to a single flag. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* Tests the bytes of a key which the pattern names; a zero byte in the pattern matches anything. */
static inline s32 matches(u128 key, u128 pattern)
{
    u128 used = zeroBytes(zeroBytes(pattern));
    u128 value;
    /* matching device: mask the key as an opaque step, which leaves the pattern load first. */
    asm("pand %0,%1,%2" : "=r"(value) : "r"(key), "r"(used));
    /* matching device: compare the words in the pattern's register. */
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(value));
    return all(pattern);
}

struct Name {
    u128 lo, hi;
};

struct Params {
    Name slots[18];
    s32 kind;
    u8 pad244[8];
    s32 count;
    u8 pad250[0x10];
    Name extra;
    u8 pad280[0xC0];
    Name last;
};

extern "C" {
extern const u128 D_006B8D60;
extern const char D_006B8C58[], D_006B8D70[], D_006B8D80[], D_006B8D90[];
extern const char D_006B8DA8[], D_006B8DC0[], D_006B8DD8[];
/* matching device: the name is passed by reference; the definition takes the same address as a pointer. */
void *entities_find_0020B130(const Name &);
void func_00443378(Params *);
void Octaword_fromText(Name *, const char *);
/* matching device: the returned pointer is not used here. */
void BreakableEntity_create(Params *);
}

extern "C" void func_0044310C(void *, const Name &key)
{
    if (matches(key.lo, D_006B8D60) && !entities_find_0020B130(key)) {
        Params params;
        Name part;
        func_00443378(&params);
        Octaword_fromText(&part, D_006B8D70);
        params.slots[2] = part;
        params.slots[3] = key;
        params.kind = 12;
        Octaword_fromText(&part, D_006B8C58);
        params.extra = part;
        Octaword_fromText(&part, D_006B8D80);
        params.slots[6] = part;
        Octaword_fromText(&part, D_006B8D90);
        params.slots[10] = part;
        Octaword_fromText(&part, D_006B8DA8);
        params.slots[11] = part;
        Octaword_fromText(&part, D_006B8DC0);
        params.slots[12] = part;
        Octaword_fromText(&part, D_006B8DD8);
        params.last = part;
        Octaword_fromText(&part, D_006B8C58);
        params.slots[4] = part;
        Octaword_fromText(&part, D_006B8C58);
        params.slots[5] = part;
        params.count = 250;
        BreakableEntity_create(&params);
    }
}
