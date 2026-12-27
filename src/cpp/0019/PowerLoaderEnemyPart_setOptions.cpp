#include "common.h"
#include "name_compare.h"

static inline s32 equalLow(s128 a, s128 b)
{
    /* matching device: keep the compare and pack together for the second key. */
    s128 packed;
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0"
        : "=r"(packed) : "r"(a), "r"(b));
    /* matching device: schedule the mask inversion and zero test separately. */
    u64 n;
    asm("nor %0,$0,%1" : "=r"(n) : "r"(packed));
    s32 eq;
    /* matching device: reduce the inverted mask to a zero test. */
    asm("sltiu %0,%1,1" : "=r"(eq) : "r"(n));
    return eq;
}

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return sameName(lo, n.lo) && sameName(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
extern Name D_006D2AE0, D_006D2B00;
extern char D_006D2B20[];
void *ExdbPowerLoaderProfile_getTypeName();
void *configPool_findTable(const char *, void *);
s32 ExdbPowerLoaderProfile_findRow(void *, Name *);
}

/* The two paths write an ID and a flag at separate offsets in the same state. */
struct Data { u8 pad[0x28]; s32 id; u8 gap[0x6FE - 0x2C]; u8 flag; };
struct Obj { u8 pad[4]; Data *state; };

/* Selects a named loader profile or enables the appearance flag when the corresponding option is supplied. */
extern "C" void PowerLoaderEnemyPart_setOptions(Obj *self, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name first;
    first = D_006D2AE0;
    if (key == first) {
        void *item = configPool_findTable(D_006D2B20, ExdbPowerLoaderProfile_getTypeName());
        Data *d = self->state;
        Name name;
        Octaword_fromText(&name, args[1]);
        d->id = ExdbPowerLoaderProfile_findRow(item, &name);
    } else {
        Name second;
        s128 lo = D_006D2B00.lo;
        s128 hi = D_006D2B00.hi;
        second.lo = lo;
        s32 eq = equalLow(key.lo, lo);
        /* matching device: keep the high half live through the low comparison and store. */
        asm("" : "+r"(hi) : "r"(eq), "m"(second.lo));
        second.hi = hi;
        s32 equal = eq && sameName(key.hi, second.hi);
        if ((u8)equal)
            self->state->flag = 1;
    }
}
