#include "common.h"
#include "mmi.h"

/* A 32-byte name, copied one half at a time. */
struct Key {
    u128 half[2];

    Key(const Key &other)
    {
        half[0] = other.half[0];
        half[1] = other.half[1];
    }
};

static inline bool operator==(const Key &a, const Key &b)
{
    return EQ128(a.half[0], b.half[0]) && EQ128(a.half[1], b.half[1]);
}

static inline bool operator!=(const Key &a, const Key &b) { return !(a == b); }

/* Layouts inferred from the field accesses below. */
struct Body { u8 pad[0xFC]; s32 id; };
struct Owner { u8 pad[0x14]; Body *body; };
struct Action { void *vt; Owner *owner; };

/* matching device: give the guard bytes of the two static tables their address names. */
asm("D_0072D508 = _ZGVZ13func_00567958E5first");
asm("D_0072D500 = _ZGVZ13func_00567958E6second");

extern "C" {
extern s32 D_0064991C;
extern s32 D_00698E48;
extern const Key D_00706C40, D_00706C60, D_00706C80, D_00706CA0, D_00706CC0, D_00706CE0;
void *func_0025F0CC(void);
const Key *func_0025F26C(void *, s32);
s32 func_0036F508(void *, s32, s32);

static inline bool isMode(s32 mode) { return D_0064991C == mode; }

/* Picks a random name from one of two tables, other than the current one. */
const Key *func_00567958(Action *self)
{
    /* matching device: the labels give the tables their address names. */
    static const Key first[3] asm("D_007727C0") = { D_00706C40, D_00706C60, D_00706C80 };
    static const Key second[3] asm("D_00772820") = { D_00706CA0, D_00706CC0, D_00706CE0 };

    const Key *table = isMode(2) ? first : second;
    s32 id = self->owner->body->id;
    const Key *current = func_0025F26C(func_0025F0CC(), id);
    const Key *next;
    do {
        next = &table[func_0036F508(&D_00698E48, 0, 3)];
    } while (!(*next != *current));
    return next;
}
}
