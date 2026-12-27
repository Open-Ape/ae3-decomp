#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

/* The lookup key at 0x100 consists of two quadwords. */
struct Key {
    u128 lo, hi;
};

struct Obj {
    u8 pad[0x100];
    Key key;
};

extern u128 D_00718940; /* "ValueIfc" */
extern "C" Entity *entities_findByName(const Key *);

/* Finds the object whose value drives the movement of the bar, 0 if the settings name none or it does not exist. */
extern "C" s32 HangerEntity_getValueSource(Obj *p)
{
    s32 empty = 0;
    s32 first = emptyNameAsm4(p->key.lo);
    /* matching device: adjust the lookup argument while retaining the object for the high half. */
    register const Key *key asm("a0") = &p->key;
    if (first)
        empty = emptyNameAsm4(p->key.hi) != 0;

    /* matching device: retain the byte test where the comparison paths join. */
    __asm__("" : "+r"(empty));
    if (empty & 0xFF)
        return 0;

    Entity *entry = entities_findByName(key);
    if (entry)
        return (s32)entry->query(D_00718940);
    return 0;
}
