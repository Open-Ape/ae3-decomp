/* matching device: -fno-schedule-insns preserves the two halves of the key test. */
#include "common.h"
#include "mmi.h"

/* The lookup key at 0x100 consists of two quadwords. */
struct Key {
    u128 lo, hi;
};

struct Obj {
    u8 pad[0x100];
    Key key;
};

/* The call uses the third virtual slot of the lookup result. */
struct Entry {
    virtual void slot0();
    virtual void slot1();
    virtual s32 slot2(u128);
};

extern u128 D_00718940;
extern "C" Entry *func_0020B150(const Key *);

extern "C" s32 func_005DE660(Obj *p)
{
    s32 empty = 0;
    s32 first = EQ128_ZERO(p->key.lo);
    /* matching device: adjust the lookup argument while retaining the object for the high half. */
    register const Key *key asm("a0") = &p->key;
    if (first)
        empty = EQ128_ZERO(p->key.hi) != 0;

    /* matching device: retain the byte test where the comparison paths join. */
    __asm__("" : "+r"(empty));
    if (empty & 0xFF)
        return 0;

    Entry *entry = func_0020B150(key);
    if (entry)
        return entry->slot2(D_00718940);
    return 0;
}
