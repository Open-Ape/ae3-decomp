#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each half of a name is compared as four packed words. */
static inline s64 equalLow(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    u64 differs = ~bits;
    s64 result = 0;
    if (differs == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

static inline s32 equalHigh(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask and keep the flag as a word. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;

    Name() {}
    Name(s32) : lo(0), hi(0) {}
    bool operator==(const Name &other) const { return equalLow(lo, other.lo) && equalHigh(hi, other.hi); }
};

struct Property {
    u8 pad[4];
    bool enabled;
};

/* The object found by name; its third virtual function looks up a property. */
struct Entry {
    virtual void unk0();
    virtual void unk4();
    virtual Property *find(u128 key);
};

struct Holder;

extern "C" {
extern u128 D_0071A0A0;
/* matching device: the matched C definition spells the returned name as an explicit result pointer. */
Name func_00380008(Holder *self);
Entry *entities_find_0020B150(const Name &name);
}

/* An unnamed holder counts as enabled; otherwise its entry must have the property switched on. */
extern "C" bool func_0038003C(Holder *self)
{
    bool unnamed = func_00380008(self) == Name(0);
    bool enabled = true;

    if (!unnamed) {
        Entry *entry = entities_find_0020B150(func_00380008(self));
        if (entry) {
            Property *property = entry->find(D_0071A0A0);
            enabled = property ? property->enabled : false;
        } else {
            enabled = false;
        }
    }
    return enabled;
}
